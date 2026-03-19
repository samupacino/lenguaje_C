#include <stdio.h>
#include <stdlib.h>

#include <netinet/in.h>

#include <unistd.h>

#include <arpa/inet.h>

#include <sys/socket.h>

#include <netdb.h>

#include <errno.h>

#include <string.h>


int main(int argc, char *argv[])
{


    //http://api.test/



    const char *hosting = "localhost";

    struct hostent *my_hosting = gethostbyname(hosting);


    if(!my_hosting){
        perror("ERROR");
        return EXIT_FAILURE;
    }

    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, my_hosting->h_addr_list[0], ip, INET_ADDRSTRLEN);

    printf("%s", ip);

    struct sockaddr_in configuracion;


    memset(&configuracion, 0, sizeof(configuracion));

    configuracion.sin_family = AF_INET;
    configuracion.sin_port = htons(8080);


    memcpy(&configuracion.sin_addr, my_hosting->h_addr_list[0], my_hosting->h_length);

    int descriptor_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(descriptor_socket < 0){
        perror("SOCKET: ");
        return EXIT_FAILURE;
    }
    int conectar_socket = connect(descriptor_socket, (const struct sockaddr *)&configuracion, sizeof(configuracion));

    if(conectar_socket < 0){
        perror("CONNECT: ");
        return EXIT_FAILURE;
    }

    /*const char *http =
    "GET / HTTP/1.1\r\n"
    "Host: api.test\r\n"
    "Connection: Close\r\n"
    "\r\n";*/

    const char *http = "SAMUEL CON CTM\n";



    size_t total_cadena = strlen(http);
    size_t acumulado_cadena = 0;

    while(acumulado_cadena < total_cadena){

        ssize_t escrito =  write(descriptor_socket, http + acumulado_cadena, total_cadena - acumulado_cadena);

        if(escrito < 0){

            if(errno == EINTR){
                continue;
            }
            perror("WRITE: ");
            close(descriptor_socket);
            return EXIT_FAILURE;
        }

        acumulado_cadena = acumulado_cadena + (size_t)escrito;


    }
    shutdown(descriptor_socket,SHUT_WR);

    char datos[4096];

    while(1){

        ssize_t leido = read(descriptor_socket, datos, sizeof(datos));

        if(leido < 0){
            if(errno == EINTR){
                continue;
            }
            perror("READ: ");
            close(descriptor_socket);
            return  EXIT_FAILURE;
        }else if(leido == 0){

            break;

        }else{

            fwrite(datos, 1, (size_t)leido, stdout);
        }

    }

    close(descriptor_socket);
    return 0;
}
