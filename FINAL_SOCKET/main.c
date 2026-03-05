#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netdb.h>

#include <arpa/inet.h>

#include <sys/socket.h>
#include <netinet/in.h>

#include <errno.h>

#include <unistd.h>

int main(int argc, char *argv[])
{


    const char *host = "localhost";
    struct hostent *hosting = gethostbyname(host);


    if(!hosting){
        perror("HOSTENT: ");
        return EXIT_FAILURE;
    }
    char ip[INET_ADDRSTRLEN];

    //inet_pton(AF_INET, hosting->h_addr_list[0], ip);
    inet_ntop(AF_INET, hosting->h_addr_list[0], ip, INET_ADDRSTRLEN);

    printf("\n%s\n", ip);


    struct sockaddr_in configuracion;

    memset(&configuracion, 0, sizeof(configuracion));

    configuracion.sin_family = AF_INET;
    configuracion.sin_port = htons(8080);


    memcpy(&configuracion.sin_addr, hosting->h_addr_list[0], hosting->h_length);

    int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);

    if(socket_descriptor < 0){
        perror("SOCKET: ");
        return EXIT_FAILURE;
    }

    int conectar_socket = connect(socket_descriptor, (const struct sockaddr *)&configuracion, sizeof(configuracion));

    if(conectar_socket < 0){
        perror("CONNECT: ");
        close(conectar_socket);
        return EXIT_FAILURE;
    }

    const char *HTTP = "HOLA SAMUEL SOY EL CLIENTE JAJA\n";
    /*const char *HTTP =
    "GET / HTTP/1.1\r\n"
    "Host: api.test\r\n"
    "Connection: Close\r\n"
    "\r\n";*/

    int longitud_texto = strlen(HTTP);
    int total = 0;
    int escritos;

    while(total < longitud_texto){

        escritos = (int)write(socket_descriptor, HTTP + total, longitud_texto - total);

        if(escritos < 0 ){

            if(errno == EINTR){
                continue;
            }
            perror("WRITE: ");
            close(socket_descriptor);
            return EXIT_FAILURE;

        }
        total = total + escritos;
    }

    shutdown(socket_descriptor,SHUT_RD);
    char RESPONSE[4096];
    int leido;

    while(1){

        leido = (int)read(socket_descriptor, RESPONSE, sizeof(RESPONSE));

        if(leido > 0){

            fwrite(RESPONSE, 1, leido, stdout);

        }else if(leido == 0){

            break;

        }else{
            if(errno == EINTR){
                continue;
            }
            perror("READ: ");
            close(socket_descriptor);
            return EXIT_FAILURE;
        }

    }
    close(socket_descriptor);
    return 0;
}
