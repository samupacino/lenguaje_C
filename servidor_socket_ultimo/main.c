#include <stdio.h>
#include <stdlib.h>

#include <netinet/in.h>
#include <sys/socket.h>

#include <errno.h>

#include <unistd.h>

#include <signal.h>

volatile sig_atomic_t running = 1;
int socket_servidor_global = -1;

void parar(int sig) {
    (void)sig;
    running = 0;

     if (socket_servidor_global != -1) {
        close(socket_servidor_global); // 🔥 despierta accept()
        socket_servidor_global = -1;
    }

}


int main(int argc, char *argv[])
{
    signal(SIGINT, parar);   // Ctrl+C
    signal(SIGTERM, parar);  // systemctl stop (a veces)



    int socket_servidor = socket(AF_INET, SOCK_STREAM, 0);

    if(socket_servidor < 0){
        perror("SOCKET SERVER: ");
        return EXIT_FAILURE;
    }

    int opt = 1;
    setsockopt(socket_servidor, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    socket_servidor_global = socket_servidor;

    struct sockaddr_in configuracion;
    configuracion.sin_port = htons(8080);
    configuracion.sin_family = AF_INET;
    configuracion.sin_addr.s_addr = INADDR_ANY;

    int bind_server = bind(socket_servidor, (const struct sockaddr *)&configuracion, sizeof(configuracion));

    if(bind_server < 0){
        perror("BIND SERVER: ");
        close(socket_servidor);
        return EXIT_FAILURE;
    }

    int listen_server = listen(socket_servidor, 5);
    if(listen_server < 0){
        perror("LISTEN SERVER: ");
        close(socket_servidor);
        return EXIT_FAILURE;
    }

    while(1){

        int socket_accept = accept(socket_servidor, NULL, NULL);
        if(socket_accept < 0){

            if(errno == EINTR){
                continue;
            }
            perror("SOCKET ACCEPT: ");
            break;
        }


        char respuesta_cliente[4096];
        while(1){
            ssize_t read_cliente = read(socket_accept, respuesta_cliente, sizeof(respuesta_cliente));

            if(read_cliente > 0){
                fwrite(respuesta_cliente, 1, (size_t)read_cliente, stdout);
                fflush(stdout);
            }else if(read_cliente == 0){
                break;
            }else{

                if(errno == EINTR){
                    continue;
                }
                perror("READ CLIENTE: ");
                break;
            }
        }
        close(socket_accept);
    }


    close(socket_servidor);

    printf("\nEXITOSO\n");



    return 0;
}
