#pragma once

#include "../link/game_link.h"

struct sp_port;

class RemoteDino {
public:
  explicit RemoteDino(const char *portName) : portName_(portName) {}
  ~RemoteDino();
  RemoteDino(const RemoteDino &) = delete;
  RemoteDino &operator=(const RemoteDino &) = delete;

  void Poll(double now, unsigned actions);
  bool IsLive(double now) const;
  const DinoScene &Scene() const { return scene_; }

private:
  bool Open();
  void Close();

  const char *portName_;
  sp_port *port_ = nullptr;
  game_link::LineReader reader_;
  DinoScene scene_;
  double retryAt_ = 0;
  double openedAt_ = 0;
  double lastSceneAt_ = -1;
  unsigned pendingActions_ = 0;
  std::string outgoing_;
  std::size_t written_ = 0;
};
