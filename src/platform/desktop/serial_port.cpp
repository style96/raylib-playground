#include "serial_port.h"
#include "../../spectator/frame_protocol.h"

#ifdef _WIN32
#include <string>
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <poll.h>
#include <termios.h>
#include <unistd.h>
#endif

SerialPort::~SerialPort() { Close(); }

#ifdef _WIN32
namespace {
bool ConfigurePort(HANDLE handle) {
  DCB settings{};
  settings.DCBlength = sizeof(settings);
  if (!GetCommState(handle, &settings)) {
    return false;
  }
  settings.BaudRate = spectator::baudRate;
  settings.ByteSize = 8;
  settings.Parity = NOPARITY;
  settings.StopBits = ONESTOPBIT;
  settings.fBinary = TRUE;
  settings.fParity = FALSE;
  settings.fOutxCtsFlow = FALSE;
  settings.fOutxDsrFlow = FALSE;
  settings.fDtrControl = DTR_CONTROL_DISABLE;
  settings.fDsrSensitivity = FALSE;
  settings.fOutX = FALSE;
  settings.fInX = FALSE;
  settings.fErrorChar = FALSE;
  settings.fNull = FALSE;
  settings.fRtsControl = RTS_CONTROL_DISABLE;
  settings.fAbortOnError = FALSE;

  // Return immediately with the bytes already in the receive buffer.
  COMMTIMEOUTS timeouts{};
  timeouts.ReadIntervalTimeout = MAXDWORD;
  return SetCommState(handle, &settings) && SetCommTimeouts(handle, &timeouts);
}
} // namespace

bool SerialPort::Open(const char *device) {
  Close();
  std::string path = R"(\\.\)";
  path += device;
  HANDLE handle = CreateFileA(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
                              nullptr, OPEN_EXISTING, 0, nullptr);
  if (handle == INVALID_HANDLE_VALUE) {
    return false;
  }
  handle_ = handle;
  if (!ConfigurePort(handle_)) {
    Close();
  }
  return IsOpen();
}

void SerialPort::Close() {
  if (IsOpen()) {
    CloseHandle(handle_);
    handle_ = nullptr;
  }
}

bool SerialPort::IsOpen() const { return handle_ != nullptr; }

int SerialPort::Read(std::span<char> buffer) const {
  DWORD count{};
  if (!ReadFile(handle_, buffer.data(), static_cast<DWORD>(buffer.size()),
                &count, nullptr)) {
    return -1;
  }
  return static_cast<int>(count);
}

#else
namespace {
bool ConfigurePort(int fd) {
  termios settings{};
  if (tcgetattr(fd, &settings) != 0) {
    return false;
  }
  cfmakeraw(&settings);
  settings.c_cflag &= ~CSTOPB;
  settings.c_cflag |= CLOCAL | CREAD;
  settings.c_iflag &= ~(IXON | IXOFF | IXANY);
#ifdef CRTSCTS
  settings.c_cflag &= ~CRTSCTS;
#endif
  static_assert(spectator::baudRate == 115200);
  return cfsetispeed(&settings, B115200) == 0 &&
         cfsetospeed(&settings, B115200) == 0 &&
         tcsetattr(fd, TCSANOW, &settings) == 0;
}
} // namespace

bool SerialPort::Open(const char *device) {
  Close();
  fd_ = open(device, O_RDONLY | O_NOCTTY | O_NONBLOCK);
  if (IsOpen() && !ConfigurePort(fd_)) {
    Close();
  }
  return IsOpen();
}

void SerialPort::Close() {
  if (IsOpen()) {
    close(fd_);
    fd_ = -1;
  }
}

bool SerialPort::IsOpen() const { return fd_ >= 0; }

int SerialPort::Read(std::span<char> buffer) const {
  pollfd port{fd_, POLLIN, 0};
  if (poll(&port, 1, 0) < 0) {
    return errno == EINTR ? 0 : -1;
  }
  if (port.revents & (POLLERR | POLLHUP | POLLNVAL)) {
    return -1;
  }
  if (!(port.revents & POLLIN)) {
    return 0;
  }
  const auto count = read(fd_, buffer.data(), buffer.size());
  if (count < 0 && (errno == EAGAIN || errno == EINTR)) {
    return 0;
  }
  return count == 0 ? -1 : static_cast<int>(count);
}
#endif
