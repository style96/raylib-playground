#include "remote_dino.h"

#include <libserialport.h>

RemoteDino::~RemoteDino() { Close(); }

bool RemoteDino::Open() {
  sp_port *candidate = nullptr;
  if (sp_get_port_by_name(portName_, &candidate) != SP_OK) {
    return false;
  }
  if (sp_open(candidate, SP_MODE_READ_WRITE) != SP_OK) {
    sp_free_port(candidate);
    return false;
  }
  port_ = candidate;
  if (sp_set_baudrate(port_, game_link::baudRate) != SP_OK ||
      sp_set_bits(port_, 8) != SP_OK ||
      sp_set_parity(port_, SP_PARITY_NONE) != SP_OK ||
      sp_set_stopbits(port_, 1) != SP_OK ||
      sp_set_flowcontrol(port_, SP_FLOWCONTROL_NONE) != SP_OK ||
      sp_flush(port_, SP_BUF_BOTH) != SP_OK) {
    Close();
    return false;
  }
  return true;
}

void RemoteDino::Close() {
  if (port_) {
    sp_close(port_);
    sp_free_port(port_);
    port_ = nullptr;
  }
  reader_ = {};
  outgoing_.clear();
  written_ = 0;
  pendingActions_ = 0;
  lastSceneAt_ = -1;
}

bool RemoteDino::IsLive(double now) const {
  return lastSceneAt_ >= 0 && now - lastSceneAt_ < 1;
}

void RemoteDino::Poll(double now, unsigned actions) {
  if (!port_) {
    if (now < retryAt_) {
      return;
    }
    retryAt_ = now + 1;
    if (!Open()) {
      return;
    }
    openedAt_ = now;
  }

  char buffer[2048];
  const int count = sp_nonblocking_read(port_, buffer, sizeof(buffer));
  if (count < 0) {
    Close();
    return;
  }
  for (int i = 0; i < count; ++i) {
    if (reader_.Push(buffer[i]) && game_link::DecodeScene(reader_.Line(), scene_)) {
      lastSceneAt_ = now;
    }
  }
  const double lastActivity = lastSceneAt_ >= 0 ? lastSceneAt_ : openedAt_;
  if (now - lastActivity >= 3) {
    Close();
    retryAt_ = now + 1;
    return;
  }
  if (!IsLive(now)) {
    pendingActions_ = 0;
  } else {
    pendingActions_ |= actions;
  }

  if (outgoing_.empty() && pendingActions_) {
    outgoing_ = game_link::EncodeInput(pendingActions_);
    pendingActions_ = 0;
  }
  if (outgoing_.empty()) {
    return;
  }
  const int countWritten = sp_nonblocking_write(
      port_, outgoing_.data() + written_, outgoing_.size() - written_);
  if (countWritten < 0) {
    Close();
    return;
  }
  written_ += countWritten;
  if (written_ == outgoing_.size()) {
    outgoing_.clear();
    written_ = 0;
  }
}
