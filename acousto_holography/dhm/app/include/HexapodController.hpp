#include <iostream>
#include <unistd.h> 
#include <stdio.h> 
#include <sys/socket.h> 
#include <stdlib.h> 
#include <netinet/in.h> 
#include <arpa/inet.h>
#include <string.h> 

using namespace std;

class HexapodController
{
public:
    void Connect();
    void SendMovementCommand();
    void SendCommand(char* command);

private:
    char buffer[1024] = {0}; 
    struct sockaddr_in address;
    int sock = 0, valread;
    struct sockaddr_in serv_addr;
};