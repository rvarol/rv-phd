#include "HexapodController.hpp"

#define PORT 5001

void HexapodController::Connect()
{
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) 
    { 
        printf("\n Socket creation error \n"); 
        //return -1; 
    } 

    memset(&serv_addr, '0', sizeof(serv_addr)); 
   
    serv_addr.sin_family = AF_INET; 
    serv_addr.sin_port = htons(PORT); 
       
    // Convert IPv4 and IPv6 addresses from text to binary form 
    if(inet_pton(AF_INET, "192.168.254.254", &serv_addr.sin_addr)<=0)  
    { 
        printf("\nInvalid address/ Address not supported \n"); 
        //return -1; 
    } 
   
    int result = connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    if (result < 0) 
    { 
        printf("\nConnection Failed: %d \n", result); 
        //return -1; 
    }
}

void HexapodController::SendMovementCommand() {
}

void HexapodController::SendCommand(char* command)
{
    send(sock , command , strlen(command) , 0 );

    printf("Command sent: %s\n", command);
    //valread = read( sock , buffer, 1024);

    //printf("Reply received: %s\n", buffer); 
}