#include <vector>
#include <cstdint>
#include <optional>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/ip_icmp.h>
#include <cstring>
#include <unistd.h>
#include <iostream>

struct IPv4 {
    uint8_t oct1_;
    uint8_t oct2_;
    uint8_t oct3_;
    uint8_t oct4_;
    std::vector<uint16_t> work_ports_;
    bool operator==(const IPv4& left){
        if(oct1_ != left.oct1_){
            return false;
        }
        if(oct2_ != left.oct2_){
            return false;
        }
        if(oct3_ != left.oct3_){
            return false;
        }
        if(oct4_ != left.oct4_){
            return false;
        }
        return true;
    }
    bool operator!=(const IPv4& left){
        return !(*this==left);
    }
    void nextIp(){
        const uint8_t MAX_OCT = 255;
        const uint8_t MIN_OCT = 0;
        if(oct4_== MAX_OCT){
            oct4_ = MIN_OCT;
            if(oct3_ == MAX_OCT){
                oct3_ = MIN_OCT;
                if(oct2_ == MAX_OCT){
                    oct2_ = MIN_OCT;
                    if(oct1_ == MAX_OCT){
                        std::cerr << "MAX SIZE IPv4 OCT 1" << std::endl;
                    } else {
                        ++oct1_;
                    }
                } else {
                    ++oct2_;
                }
            } else {
                ++oct3_;
            }
        } else {
            ++oct4_;
        }

    }
};

IPv4 createIpToString(const std::string& ipString);

std::string getStringIp(const IPv4& ip);

// в классе сканер реализован функционал сканирования сети
class scanner
{
public:
    void setIntervalPorts(uint16_t start, uint16_t end);
    void setIntervalIp(const IPv4& start, const IPv4& end);
    // std::optional<std::vector<IPv4>> getWorkIp();
    void setWaitTimer(int sec, int usec = 0);
    std::vector<std::string> getPingIp();

private:
    bool getNextIP(std::string& ip);
    bool checkIp(const char* targetIp, uint16_t seq = 1);
    uint16_t minPort_, maxPort;
    IPv4 startIp_, endIp_;
    std::optional<IPv4> workIp_;
};
