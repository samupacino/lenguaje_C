/*
 * ================================
 * CLIENTE HTTP BÁSICO EN C
 * ================================
 * Este programa:
 * 1) Resuelve un dominio (DNS)
 * 2) Crea un socket TCP
 * 3) Se conecta a un servidor HTTP (puerto 80)
 * 4) Envía una petición HTTP GET (texto)
 * 5) Lee y muestra la respuesta
 *
 * IMPORTANTE:
 * - HTTP es SOLO TEXTO
 * - Todo lo demás es TCP + sistema operativo (Linux)
 */


/* ============================================================
 * LIBRERÍAS (HEADERS) USADAS
 * ============================================================
 */

/*
 * <stdio.h>
 *  - printf()
 *  - perror()
 *  Estas funciones son del C estándar (ISO C)
 */
#include <stdio.h>

/*
 * <stdlib.h>
 *  - exit(), EXIT_SUCCESS, EXIT_FAILURE
 *  En este código no se usa mucho, pero es C estándar
 */
#include <stdlib.h>

/*
 * <string.h>
 *  - strlen()   → contar longitud de string
 *  - memset()   → inicializar memoria
 *  - memcpy()   → copiar memoria
 *  C estándar
 */
#include <string.h>

/*
 * <unistd.h>
 *  - read()   → leer desde un descriptor (archivo/socket)
 *  - write()  → escribir en un descriptor
 *  - close()  → cerrar descriptor
 *  NO es C estándar, es POSIX (Linux/Unix)
 */
#include <unistd.h>

/*
 * <arpa/inet.h>
 *  - htons()       → host to network short
 *  - inet_ntoa(), inet_pton(), etc.
 *  Utilidades de red (IP y puertos)
 */
#include <arpa/inet.h>

/*
 * <netdb.h>
    En C (POSIX / BSD sockets), struct hostent es la estructura clásica
    que devuelve gethostbyname() cuando resuelves un nombre DNS a direcciones IP.

 *  - gethostbyname()
 *  - struct hostent
 *  Funciones de resolución DNS
 */
#include <netdb.h>

/*
 * <sys/socket.h> NO está incluido explícitamente aquí,
 * pero socket(), connect(), AF_INET y SOCK_STREAM
 * suelen llegar por includes indirectos.
 *
 * FORMA CORRECTA (recomendada):
 *   #include <sys/socket.h>
 *   #include <netinet/in.h>
 */


/* ============================================================
 * FUNCIÓN PRINCIPAL
 * ============================================================
 */

int main() {



    /*
     * host:
     *  - Es el nombre del servidor al que nos conectaremos
     *  - Aquí usamos example.com (servidor real de prueba)
     */
    const char *host = "api.test";

    /*
     * port:
     *  - Puerto del servicio
     *  - 80 es HTTP (sin cifrado)
     */
    const int port = 80;

    /*
     * struct hostent *server
     *  - Estructura que devuelve gethostbyname()
     *  - Contiene direcciones IP del dominio
     *  - Definida en <netdb.h>
     */
    struct hostent *server;

    /*
     * struct sockaddr_in serv_addr
     *  - Estructura que representa una dirección IPv4
     *  - Contiene:
     *      sin_family → AF_INET (IPv4)
     *      sin_port   → puerto
     *      sin_addr   → dirección IP
     *  - Definida en <netinet/in.h>

     struct sockaddr_in {
        sa_family_t    sin_family; // AF_INET
        in_port_t      sin_port;   // Puerto
        struct in_addr sin_addr;   // ← AQUÍ
        char           sin_zero[8];
    };


     */
    struct sockaddr_in serv_addr;

    /*
     * sock:
     *  - Descriptor de archivo (file descriptor)
     *  - Representa el socket en el sistema operativo
     */
    int sock;

    /*
     * buffer:
     *  - Memoria donde guardaremos la respuesta del servidor
     */
    char buffer[4096];


    /* ========================================================
     * 1️⃣ RESOLVER DNS
     * ========================================================
     */

    /*
     * gethostbyname()
     *  - Convierte "example.com" → dirección IP
     *  - Función POSIX / BSD sockets
     *  - Declarada en <netdb.h>


    #include <netdb.h>
     struct hostent {
        char  *h_name;
        char **h_aliases;
        int    h_addrtype;
        int    h_length;
        char **h_addr_list;
    };

     */
    server = gethostbyname(host);

    if (server == NULL) {
        /*
         * perror()
         *  - Imprime el último error del sistema
         *  - Declarada en <stdio.h>
         */
        perror("Error DNS");
        return 1;
    }


    /* ========================================================
     * 2️⃣ CREAR SOCKET
     * ========================================================
     */

    /*
     * socket()
     *  - Crea un socket (canal de comunicación)
     *  - Declarada en <sys/socket.h>
     *
     * Parámetros:
     *  AF_INET       → familia de direcciones IPv4
     *                 (macro definida en <netinet/in.h>)
     *
     *  SOCK_STREAM   → tipo flujo → TCP
     *                 (macro definida en <sys/socket.h>)
     *
     *  0             → protocolo por defecto (TCP)
     */


    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_T);

    if (sock < 0) {
        perror("Error socket");
        return 1;
    }


    /* ========================================================
     * 3️⃣ CONFIGURAR DIRECCIÓN DEL SERVIDOR
     * ========================================================
     */

    /*
     * memset()
     *  - Inicializa memoria a cero
     *  - Declarada en <string.h>
     */
    memset(&serv_addr, 0, sizeof(serv_addr));

    /*
     * sin_family:
     *  - Tipo de dirección
     *  - AF_INET = IPv4
     */
    serv_addr.sin_family = AF_INET;

    /*
     * htons()
     *  - Convierte el puerto del orden del host
     *    al orden de red (big-endian)
     *  - Declarada en <arpa/inet.h>
     */

    serv_addr.sin_port = htons(port);

    /*
     * memcpy()
     *  - Copia la IP obtenida por DNS
     *  - server->h_addr contiene la IP en binario
     *  - Declarada en <string.h>
     */

inet_nto
     /*

         struct in_addr {
            uint32_t s_addr;   // Dirección IPv4 en formato binario (network byte order)
         };

     */

    memcpy(&serv_addr.sin_addr.s_addr,
           server->h_addr,
           server->h_length);


    /* ========================================================
     * 4️⃣ CONECTAR AL SERVIDOR (TCP HANDSHAKE)
     * ========================================================
     */

    /*
     * connect()
     *  - Establece la conexión TCP
     *  - Hace internamente el handshake TCP
     *  - Declarada en <sys/socket.h>
     *
     * (struct sockaddr*) es un casteo porque connect()
     * espera una estructura genérica.
     */
    if (connect(sock, (struct sockaddr*)&serv_addr,
                sizeof(serv_addr)) < 0) {
        perror("Error connect");
        close(sock);  // close() viene de <unistd.h>
        return 1;
    }


    /* ========================================================
     * 5️⃣ ENVIAR REQUEST HTTP (TEXTO)
     * ========================================================
     */

    /*
     * request:
     *  - Esto ES HTTP
     *  - Es solo TEXTO plano
     *  - \r\n = fin de línea HTTP
     *  - Línea vacía final = fin de headers
     */
    const char *request =
        "GET / HTTP/1.1\r\n"
        "Host: example.com\r\n"
        "Connection: close\r\n"
        "\r\n";

    /*
     * write()
     *  - Envía bytes por el socket
     *  - Declarada en <unistd.h>
     */
    write(sock, request, strlen(request));


    /* ========================================================
     * 6️⃣ LEER RESPONSE HTTP
     * ========================================================
     */

    int bytes;

    /*
     * read()
     *  - Lee bytes desde el socket
     *  - Declarada en <unistd.h>
     *  - Devuelve:
     *      > 0  → bytes leídos
     *      = 0  → el servidor cerró conexión
     *      < 0  → error
     */
    while ((bytes = read(sock, buffer,
                          sizeof(buffer) - 1)) > 0) {

        buffer[bytes] = '\0'; // terminar string
        printf("%s", buffer); // imprimir texto recibido
    }


    /* ========================================================
     * 7️⃣ CERRAR SOCKET
     * ========================================================
     */

    /*
     * close()
     *  - Cierra el descriptor (socket)
     *  - Libera recursos del sistema
     *  - Declarada en <unistd.h>
     */
    close(sock);

    return 0;
}

