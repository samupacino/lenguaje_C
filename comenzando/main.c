    #include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netdb.h>

#include <netinet/in.h>
#include <arpa/inet.h>

#include <unistd.h>

#include <sys/socket.h>

#include <errno.h>

int main(int argc, char *argv[])
{

    const char *host = "api.test";
    struct hostent *datos_host = gethostbyname(host);

    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, datos_host->h_addr_list[0], ip, INET_ADDRSTRLEN);

    printf("JAJAJA: %d\n",INET_ADDRSTRLEN);
    printf("%s\n", ip);

    struct sockaddr_in configuracion;



    configuracion.sin_family = AF_INET;
    configuracion.sin_port = htons(80);


    memcpy(&configuracion.sin_addr, datos_host->h_addr_list[0], datos_host->h_length);


    int descriptor = socket(AF_INET, SOCK_STREAM, 0);

    //printf("descriptor: %d", descriptor);
    if(descriptor < 0){
        perror("socket: ");
        return EXIT_FAILURE;
    }


    const char *request =
    "GET / HTTP/1.1\r\n"
    "Host: api.test\r\n"
    "Connection: Close\r\n"
    "\r\n";





    int estado_conectar = connect(descriptor, (const struct sockaddr *)&configuracion, sizeof(configuracion));

    if(estado_conectar < 0 ){

        perror("connect: ");
        return EXIT_FAILURE;
    }

    int longtidud = strlen(request);
    int total = 0;
    int acumulado = 0;

    while(acumulado < longtidud){

        total =  (int)write(descriptor, (request + acumulado), (longtidud - acumulado));

        if(total < 0 ){

            if(errno == EINTR){
                continue;
            }
            perror("write: ");
            return EXIT_FAILURE;
        }


       acumulado = acumulado + total;

    }

    char datos[4096];
    while(1){

        int response_server =  (int)read(descriptor, datos, sizeof(datos));

        if(response_server > 0){

            fwrite(datos, 1, response_server, stdout);

        }else if(response_server == 0){

            break;

        }else{
            if(errno == EINTR){
                continue;
            }
            perror("read: ");
            close(descriptor);
            return EXIT_FAILURE;
        }
    }

    close(descriptor);

    printf("\n\n< FINAL PROGRAMA >\n");
    return EXIT_SUCCESS;
}
