#include "scanner.h"

int createRawSocket(){
    int result = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (result < 0){
        std::cout << "Error create socket" << std::endl;
        if(errno == EPERM){
            std::cout << "Tip: try running with sudo/root privileges!" << std::endl;
        }
        exit(1);
    }
    // std::cout << "Create socket" << std::endl;
    return result;
}

void SetTimer(int discr, int sec = 1, int usec = 0){
    struct timeval timeout;
    timeout.tv_sec = sec;
    timeout.tv_usec = usec;
    setsockopt(discr,SOL_SOCKET,SO_SNDTIMEO,&timeout,sizeof(timeout));
    setsockopt(discr,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout));
}

uint16_t generateCheckSum(uint16_t* buf, int len){
    uint32_t sum = 0;
    while (len > 1){
        sum += *buf;
        ++buf;
        len -= 2;
    }
    if(len == 1){
        sum += *(uint8_t*)buf;
    }
    sum = (sum>>16) + (sum & 0xFFFF);
    return (uint16_t)(~sum);
}

icmphdr createIcmphdr(uint16_t seq = 0){
    struct icmphdr icmp;
    icmp.type = ICMP_ECHO;
    icmp.code = 0;
    icmp.un.echo.id = getpid();
    icmp.un.echo.sequence = seq;
    icmp.checksum = 0;
    icmp.checksum = generateCheckSum((uint16_t*)&icmp,sizeof(icmp));
    return icmp;
}

sockaddr_in generateSockAddr(const char* targetIp){
    struct sockaddr_in destAddr;
    memset(&destAddr,0,sizeof(destAddr));
    destAddr.sin_family = AF_INET;
    inet_pton(AF_INET,targetIp,&destAddr.sin_addr);
    return destAddr;
}

void sendIcmp(int sock, const icmphdr& icmp, const char* targetIp){
    auto addr = generateSockAddr(targetIp);
    int result = sendto(sock,
                        &icmp,
                        sizeof(icmp),
                        0,
                        (struct sockaddr*)&addr,
                        sizeof(addr));
    if(result <= 0){
        std::cout << "Send to filed" << std::endl;
    }
    // std::cout << "send message" << std::endl;
}

bool readIcmp(int sock){
    char buffer[1024];
    struct sockaddr_in from;
    socklen_t fromLen = sizeof(from);
    struct iphdr* ip;
    struct icmphdr* icmp;
    int bytes_received;
    SetTimer(sock);
    bytes_received = recvfrom(sock,buffer,
                              sizeof(buffer),
                              0,
                              (struct sockaddr*)&from,
                              &fromLen);
    if(bytes_received <=0){
        std::cout << "Error recvfrom" << std::endl;
        return false;
    }

    ip = (struct iphdr*) buffer;
    icmp = (struct icmphdr*)(buffer + (ip->ihl << 2));

    return (icmp->type == ICMP_ECHOREPLY && icmp->un.echo.id == getpid());
}

void scanner::setIntervalIp(const IPv4 &start, const IPv4 &end)
{
    startIp_ = start;
    endIp_ = end;
}

bool scanner::getNextIP(std::string& ip){
    if(!workIp_){
        workIp_ = {startIp_};
    }
    if(workIp_.value() != endIp_){
        ip = getStringIp(workIp_.value());
        workIp_.value().nextIp();
        return true;
    } else {
        return false;
    }
}

std::vector<std::string> scanner::getPingIp()
{
    std::vector<std::string> result;
    std::string ip;
    while(getNextIP(ip)){
        std::cout << "IP: " << ip << std::endl;
        if(checkIp(ip.c_str())){
            result.push_back(ip);
        }
        ip.clear();
    }
    return result;
}

bool scanner::checkIp(const char* targetIp, uint16_t seq)
{
    int sock = createRawSocket();
    for(uint16_t step = 1; step <= seq; ++step){
        auto icmp = createIcmphdr(step);
        sendIcmp(sock,icmp,targetIp);
        if(readIcmp(sock)){
            shutdown(sock, SHUT_RDWR);
            return true;
        }
    }
    shutdown(sock, SHUT_RDWR);
    return false;
}

std::string getStringIp(const IPv4 &ip)
{
    std::string result;
    result = std::to_string(ip.oct1_) + '.' + std::to_string(ip.oct2_) + '.' + std::to_string(ip.oct3_) + '.' + std::to_string(ip.oct4_);
    return result;
}

IPv4 createIpToString(const std::string &ipString)
{
    std::vector<std::string> octs;

    std::string text;
    for(auto ch : ipString){
        if('.' == ch){
            octs.push_back(text);
            text.clear();
        } else {
            text += ch;
        }
    }
    octs.push_back(text);
    IPv4 result;

    result.oct1_ = std::stoul(octs.at(0));
    result.oct2_ = std::stoul(octs.at(1));
    result.oct3_ = std::stoul(octs.at(2));
    result.oct4_ = std::stoul(octs.at(3));
    return result;
}
