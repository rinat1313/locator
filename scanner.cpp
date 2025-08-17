#include "scanner.h"

void SetTimer(int discr, int sec, int usec = 0){
    struct timeval timeout;
    timeout.tv_sec = sec;
    timeout.tv_usec = usec;
    setsockopt(discr,SOL_SOCKET,SO_SNDTIMEO,&timeout,sizeof(timeout));
    setsockopt(discr,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout));
}

std::optional<IPv4> scanner::checkIp(const IPv4 &ip)
{

}
