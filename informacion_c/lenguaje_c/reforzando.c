
#include <stdio.h>
#include <netdb.h>

#include <string.h>

#include <arpa/inet.h>

#include <netinet/in.h>


#include <sys/socket.h>

#include <unistd.h>


#include <errno.h>

int main(){

    const char *host = "api.test";
    struct hostent *server;

    server = gethostbyname(host);
    char ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET,server->h_addr_list[0],ip,INET_ADDRSTRLEN);

    printf("%s\n", ip);

    struct sockaddr_in socket_server;


    memset(&socket_server, 0, sizeof(socket_server));

    socket_server.sin_port = htons(80);
    socket_server.sin_family = AF_INET;

    memcpy(&socket_server.sin_addr.s_addr, server->h_addr_list[0], server->h_length);


    int sock = socket(AF_INET, SOCK_STREAM, 0);


    int respuesta = connect(sock, (const struct sockaddr *)&socket_server, sizeof(socket_server));


    const char *http =
    "GET / HTTP/1.1\r\n"
    "Host: api.test\r\n"
    "Connection: Close\r\n"
    "\r\n";


    size_t longitud = strlen(http);
    size_t total = 0;

    while(total < longitud){
        ssize_t enviados = write(sock, http + total, longitud - total);

        if(enviados < 0){
        /*
            Si write() retorna -1, se evalúa errno para identificar la causa del fallo.
        Cuando errno es EINTR, la llamada fue interrumpida por una señal y se reintenta la operación.
        */
            if(errno == EINTR){
                continue;
            }
            perror("write");
            return -1;

        }

        if(enviados == 0){
            fprintf(stderr,"NO HAY DATO");
            break;
        }

        total = total + (size_t)enviados;

    }

    read(sock, )



    printf("\n<- Codigo Limpio ->");

    return 0;

}
