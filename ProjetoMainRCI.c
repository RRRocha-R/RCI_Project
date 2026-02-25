#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h> 


int main(int argc, char *argv[]) {
    char buffer[128];
    char *input = malloc(128); // Aloca espaço inicial
    int net, id;
   
    while(1)
    {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            strcpy(input, buffer);
            printf("Li : %s\n", input);
        }

        char *myIP = "172.24.192.1" /*argv[1]*/;/////////////////////////////////////////////77
        char *myTCP = "59000" /*argv[2]*/;////////////////////////////////////////////////7
        char *regIP = (argc > 3) ? argv[3] : "193.136.138.142";
        char *regUDP = (argc > 4) ? argv[4] : "59000";

        //Envio de mensagens ao servidor
        if (input != NULL) 
        {
            char command[20];
            struct addrinfo hints,*res;
            struct sockaddr addr;
            socklen_t addrlen;
            ssize_t n;
            char buffer[128+1];
            
            // Leitura dos comandos enviados
            if (sscanf(input, "%s %d %d", command, &net, &id) >= 1) {
                if (strcmp(command, "join") == 0 || strcmp(command, "j") == 0) 
                {
                    printf("A processar adesao a rede %03d com id %02d...\n", net, id);
                    // 1. Criar socket UDP (socket, getaddrinfo)
                    int fd,errcode;
                    
                    fd=socket(AF_INET,SOCK_DGRAM,0);//UDP socket
                    if(fd==-1)/*error*/exit(1);

                    memset(&hints,0,sizeof hints);
                    hints.ai_family=AF_INET;//IPv4
                    hints.ai_socktype=SOCK_DGRAM;//UDP socket

                    errcode=getaddrinfo(regIP, regUDP,&hints,&res);
                    if(errcode!=0)/*error*/exit(1);
            
                    // 2. Montar string "REG tid 0 net id IP TCP"

                    int tid = 0;
                    char msg[256];
                    sprintf(msg, "REG %03d 0 %03d %02d %s %s\n", tid, net, id, myIP, myTCP);
                    printf("mensagem concatenada %s \n", msg);

                    // 3. sendto() para o servidor

                    n=sendto(fd,msg,strlen(msg),0,res->ai_addr,res->ai_addrlen);
                    if(n==-1)/*error*/exit(1);

                    // 4. recvfrom() para confirmar 
                    
                    addrlen=sizeof(addr);
                    n=recvfrom(fd,buffer,128,0,&addr,&addrlen);
                    if(n==-1)/*error*/exit(1);
                    buffer[n] = '\0';
                    printf("echo: %s\n", buffer);

                } 
                else if (strcmp(command, "leave") == 0 || strcmp(command, "l") == 0) {
                    // Lógica do REG com op=3
                    printf("A processar remoção a rede %03d com id %02d...\n", net, id);
                    // 1. Criar socket UDP (socket, getaddrinfo)
                    int fd,errcode;
                    
                    fd=socket(AF_INET,SOCK_DGRAM,0);//UDP socket
                    if(fd==-1)/*error*/exit(1);

                    memset(&hints,0,sizeof hints);
                    hints.ai_family=AF_INET;//IPv4
                    hints.ai_socktype=SOCK_DGRAM;//UDP socket

                    errcode=getaddrinfo(regIP, regUDP,&hints,&res);
                    if(errcode!=0)/*error*/exit(1);
            
                    // 2. Montar string "REG tid 0 net id IP TCP"

                    int tid = 0;
                    char msg[256];
                    sprintf(msg, "REG %03d 3 %03d %02d\n", tid, net, id);
                    printf("mensagem concatenada %s \n", msg);

                    // 3. sendto() para o servidor

                    n=sendto(fd,msg,strlen(msg),0,res->ai_addr,res->ai_addrlen);
                    if(n==-1)/*error*/exit(1);

                    // 4. recvfrom() para confirmar 
                    
                    addrlen=sizeof(addr);
                    n=recvfrom(fd,buffer,128,0,&addr,&addrlen);
                    if(n==-1)/*error*/exit(1);
                    buffer[n] = '\0';
                    printf("echo: %s\n", buffer);
                }
                else
                {
                    printf("Nada de jeito\n");
                }
            }
        }
    }

    

    
    
    free(input);
    
    return 0;
}