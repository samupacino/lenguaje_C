#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/socket.h>
#include <unistd.h>

#include <arpa/inet.h>

#include <netinet/in.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    int socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);

    if(socket_descriptor < 0){
        perror("SOCKET: ");
        return EXIT_FAILURE;
    }

    int opt = 1;
    if (setsockopt(socket_descriptor, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        close(socket_descriptor);
        return EXIT_FAILURE;
    }



    struct sockaddr_in configuracion;

    memset(&configuracion, 0, sizeof(configuracion));



    configuracion.sin_addr.s_addr = INADDR_ANY;
    configuracion.sin_port = htons(8080);
    configuracion.sin_family =AF_INET;

    int asociando = bind(socket_descriptor, (const struct sockaddr *)&configuracion,  sizeof(configuracion));

    if(asociando < 0){
        perror("BIND: ");
        close(socket_descriptor);
        return EXIT_FAILURE;
    }


    int clientes = listen(socket_descriptor, 5);

    if(clientes < 0){

        perror("LISTEN:");
        close(socket_descriptor);
        return EXIT_FAILURE;

    }


    printf("Servidor escuchando en 0.0.0.0:8080\n");
    fflush(stdout);

    while(1){


        int clientes_aceptando = accept(socket_descriptor,NULL,NULL);

        if (clientes_aceptando < 0) {
            if(errno == EINTR){
                continue;
            }
            perror("accept");
            close(socket_descriptor);
            break;
        }
        printf("Cliente conectado.\n");
        // ss -ltnp | grep ':8080'
        // nc 127.0.0.1 8080


        char datos_cliente[4096];
        ssize_t leido_datos = 0;

        while(1){

            leido_datos = read(clientes_aceptando, datos_cliente, sizeof(datos_cliente));
            if(leido_datos > 0){
                fwrite(datos_cliente, 1, leido_datos, stdout);
                //printf("\n[Servidor] imprimí %d bytes, vuelvo a leer...\n", leido_datos);
                fflush(stdout);

            }else if(leido_datos == 0){

                break;
            }else{
                if(errno == EINTR){
                    continue;
                }

                perror("READ CLIENT: ");
                close(socket_descriptor);
                break;
            }
        }
        close(clientes_aceptando);
        printf("[+] Cliente desconectado\n");
    }



    close(socket_descriptor);
    return 0;
}
