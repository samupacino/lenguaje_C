#include <stdio.h>
#include <stdlib.h>


#include <sys/socket.h>

#include <netinet/in.h>
#include <string.h>


#include <unistd.h>

#include <errno.h>

int main(int argc, char *argv[])
{




    int descritor_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(descritor_socket < 0){
        perror("SOCKET: ");
        return EXIT_FAILURE;
    }

    int opt = 1;
    int estado = setsockopt(descritor_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if(estado < 0){
        perror("setsockopt: ");
        close(descritor_socket);
        return EXIT_FAILURE;
    }


    struct sockaddr_in configuracion;
    memset(&configuracion, 0, sizeof(configuracion));

    configuracion.sin_family = AF_INET;
    configuracion.sin_port = htons(8080);

    configuracion.sin_addr.s_addr = INADDR_ANY;


    int unir_bind = bind(descritor_socket, (const struct sockaddr *)&configuracion, sizeof(configuracion));

    if(unir_bind < 0){
        perror("BIND: ");
        close(descritor_socket);
        return EXIT_FAILURE;
    }

    int escuhando  = listen(descritor_socket, 5);
    if(escuhando < 0){
        perror("LISTEN: ");
        close(descritor_socket);
        return EXIT_FAILURE;
    }


    //printf("ESUCHANDO LISTEN \n");


    while(1){

        //printf("\nENTRE\n");
        int descritor_cliente = accept(descritor_socket, NULL, NULL);

        if(descritor_cliente < 0){

            if(errno == EINTR){
                continue;
            }
            perror("ACCEPT: ");
            break;
        }

        char datos[4096];

        while(1){

            ssize_t leido_cliente =  read(descritor_cliente, datos,
                                          sizeof(datos));

            if(leido_cliente > 0){
                fwrite(datos, 1, (size_t)leido_cliente, stdout);


            }else if (leido_cliente == 0){
                break;
            }else{
                if(errno==EINTR){
                    continue;
                }
                perror("READ SERVER: ");
                break;
            }
        }

        close(descritor_cliente);
    }

    close(descritor_socket);


    return 0;
}
