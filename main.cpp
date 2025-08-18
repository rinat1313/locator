#include <iostream>
#include "scanner.h"

using namespace std;

void generateDefIpv4(IPv4& ip, uint8_t oct4){
    ip.oct1_ = 192;
    ip.oct2_ = 168;
    ip.oct3_ = 1;
    ip.oct4_ = oct4;
}

int main()
{
    cout << "Start work" << endl;
    std::optional<std::vector<std::string>> vec;
    scanner scan;
    IPv4 start, end;
    generateDefIpv4(start,1);
    generateDefIpv4(end,255);
    scan.setIntervalIp(start,end);
    vec = scan.getPingIp();
    if(vec){
        std::cout << "PING IP: " << std::endl;
        for(auto& it : vec.value()){
            std::cout << it << ";" << std::endl;
        }
    }else {
        std::cout << "no work IP" << std::endl;
    }
    return 0;
}
