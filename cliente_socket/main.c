#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netinet/in.h>
#include <arpa/inet.h>

#include <netdb.h>

#include <sys/socket.h>
#include <unistd.h>


#include <sys/types.h>

#include <errno.h>
int main(int argc, char *argv[])
{


    const char *host = "api.test";
    struct hostent *hosting = gethostbyname(host);

    if(!hosting){
        perror("HOSTENT: ");
    }
    char ip[INET_ADDRSTRLEN];


    inet_ntop(AF_INET, hosting->h_addr_list[0], ip, INET_ADDRSTRLEN);

    printf("\n%s\n", ip);

    struct sockaddr_in configuracion;
    configuracion.sin_family = AF_INET;
    configuracion.sin_port = htons(80);
    memcpy(&configuracion.sin_addr, hosting->h_addr_list[0], hosting->h_length);

    int descriptor_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(descriptor_socket < 0){
        perror("SOCKET: ");
        return EXIT_FAILURE;
    }

    int estado_conectar = connect(descriptor_socket, (const struct sockaddr *)&configuracion, sizeof(configuracion));

    if(estado_conectar < 0){
        perror("CONNECT: ");
        close(descriptor_socket);
        return EXIT_FAILURE;
    }


    const char * http =
    "GET / HTTP/1.1\r\n"
    "Host: api.test\r\n"
    "Connection: Close\r\n"
    "\r\n";


    size_t longitud_http = strlen(http);
    size_t total=0;

    while(total < longitud_http){

        ssize_t escrito_socket = write(descriptor_socket, http + total, longitud_http - total);


        if(escrito_socket < 0){
            if(errno == EINTR){
                continue;
            }
            perror("WRITE: ");
            close(descriptor_socket);
            return EXIT_FAILURE;
        }

        total = total + (size_t)escrito_socket;

    }
    shutdown(descriptor_socket,SHUT_WR);

    char respuesta[4096];

    while(1){

        ssize_t leido = read(descriptor_socket, respuesta, sizeof(respuesta));
        if(leido > 0 ){
            fwrite(respuesta, 1, leido, stdout);
            fflush(stdout);
        }else if(leido == 0){
            break;
        }else{
            if(errno == EINTR){
                continue;
            }

            perror("READ: ");
            close(descriptor_socket);
            return EXIT_FAILURE;
        }
    }

    close(descriptor_socket);
    printf("\n<------>");
    return 0;
}
