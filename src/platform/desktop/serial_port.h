#pragma once

#include <span>

class SerialPort {
public:
  SerialPort() = default;
  ~SerialPort();
  SerialPort(const SerialPort &) = delete;
  SerialPort &operator=(const SerialPort &) = delete;

  bool Open(const char *device);
  void Close();
  bool IsOpen() const;

  // Returns bytes read, zero when idle, or -1 on a port error.
  int Read(std::span<char> buffer) const;

private:
#ifdef _WIN32
  void *handle_{};
#else
  int fd_ = -1;
#endif
};
