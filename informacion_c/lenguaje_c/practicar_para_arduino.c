
#include <stdio.h>
#include <string.h>


#include <netdb.h>
#include <arpa/inet.h>

#include <netinet/in.h>
#include <sys/socket.h>

#include <unistd.h>

#include <errno.h>

int main(){

    const char *host = "api.test";
    struct hostent *server_name = gethostbyname(host);

    char ip[INET_ADDRSTRLEN];


    if(server_name == NULL){
        herror("gethostbyname");
        return 1;
    }




    inet_ntop(AF_INET,server_name->h_addr_list[0],ip,sizeof(ip));


    printf("%s\n\n", ip);


    struct sockaddr_in socket_addr;



    memset(&socket_addr,0,sizeof(socket_addr));

    socket_addr.sin_family = AF_INET;
    socket_addr.sin_port = htons(80);
    memcpy(&socket_addr.sin_addr.s_addr , server_name->h_addr_list[0] , server_name->h_length);


    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if(sock < 0 ){

        perror("socket");
    }


    if(connect(sock , (struct sockaddr *)&socket_addr , sizeof(socket_addr)) < 0 ){
        perror("connect");
        close(sock);
        return 1;
    }


    const char *request =
        "GET / HTTP/1.1\r\n"
        "Host: api.test\r\n"
        "Connection: close\r\n"
        "\r\n";


    size_t total = 0;
    size_t len = strlen(request);



    while (total < len) {

        ssize_t  n = write(sock, request + total, len - total);

        if (n == -1) {
            if (errno == EINTR) continue;
            perror("write");
            return -1;
        }

        if (n == 0) {
            // El peer cerró la conexión
            fprintf(stderr, "write devolvió 0 (no avanzó)\n");
            break;
        }

        total += (size_t)n;
    }
    printf("Enviado %zu/%zu bytes\n\n", total, len);


    char buffer[4096];
    ssize_t bytes;

    while (1) {
        bytes = read(sock, buffer, sizeof(buffer) - 1);

        if (bytes > 0) {

            //buffer[bytes] = '\0';   // terminar string
            //printf("%s", buffer);   // imprimir texto recibido

             fwrite(buffer, 1, bytes, stdout);
        }
        else if (bytes == 0) {

            // FIN: el servidor cerró la conexión
            break;
        }
        else { // bytes == -1
            if (errno == EINTR)
                continue;           // reintenta
            perror("read");
            break;
        }
    }



    printf("\nFINAL SIN FALLA CODIGO");

}
