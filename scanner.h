#ifndef SCANNER_H
#define SCANNER_H
#include <vector>
#include <cstdint>
#include <optional>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

struct IPv4 {
    uint8_t oct1_;
    uint8_t oct2_;
    uint8_t oct3_;
    uint8_t oct4_;
    std::vector<uint16_t> work_ports_;
};

// в классе сканер реализован функционал сканирования сети
class scanner
{
public:
    void setIntervalPorts(uint16_t start, uint16_t end);
    void setIntervalIp(const IPv4& start, const IPv4& end);
    std::optional<std::vector<IPv4>> getWorkIp();
    void setWaitTimer(int sec, int usec = 0);

private:
    std::optional<IPv4> checkIp(const IPv4& ip);
    uint16_t minPort_, maxPort;
    IPv4 startIp_, endIp_;
};

#endif // SCANNER_H
