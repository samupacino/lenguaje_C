#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include <netdb.h>

#include <arpa/inet.h>

#include <netinet/in.h>

#include <unistd.h>

#include <sys/socket.h>

#include <errno.h>

int main(int argc, char *argv[])
{
    const char *host = "api.test";


    struct hostent *datos_host = gethostbyname(host);

    char ip[INET_ADDRSTRLEN];

    inet_ntop(AF_INET, datos_host->h_addr_list[0], ip, INET_ADDRSTRLEN);

    //printf("%s\n", ip);


    struct sockaddr_in configuracion;

    memset(&configuracion, 0, sizeof(configuracion));

    configuracion.sin_port = htons(80);
    configuracion.sin_family = AF_INET;


    memcpy(&configuracion.sin_addr, datos_host->h_addr_list[0], datos_host->h_length);

    int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);

    int validar_conexion = connect(socket_descriptor, (const struct sockaddr *)&configuracion, sizeof(configuracion));

    if(validar_conexion < 0){
        perror("connect: ");
        return -1;
    }

    const char *http =
    "GET / HTTP/1.1\r\n"
    "Host: api.test\r\n"
    "Connection: close\r\n"
    "\r\n";

    //printf("%s", (http +1));

    int longitud = strlen(http);
    int total = 0;

    while(total < longitud){

        int contador = (int)write(socket_descriptor, http + total, longitud - total);

        if(contador < 0){

            if(errno == EINTR){
                continue;
            }
            perror("write: ");
            close(socket_descriptor);
            return -1;
        }

        total = total + contador;

    }
    char datos[4096];

    while(1){

        int datos_devueltos = (int)read(socket_descriptor, datos, sizeof(datos));

        if(datos_devueltos > 0){

            fwrite(datos, 1, datos_devueltos, stdout);

        }else if(datos_devueltos == 0){

            break;

        }else{
            if(errno == EINTR){
                continue;
            }

            perror("read: ");
            close(socket_descriptor);
            return -1;
        }



    }

    close(socket_descriptor);
}
