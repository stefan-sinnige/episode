/*
 * Copyright (C) 2002, Stefan Sinnige.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include <netinet/in.h>
#include <sys/socket.h>

extern int printf(const char*, ...);

int
main(int argc, char **argv)
{
    int sd, client_sd;
    struct sockaddr_in sa_in, client_sa_in;
    socklen_t sl = sizeof(client_sa_in);
    ssize_t nread;
    char buf[1];
    int errors = 0;

    printf("[test-echosvr]\n");
    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("socket not functioning properly\n");
        return 1;
    }
    sa_in.sin_family      = AF_INET;
    sa_in.sin_port        = htons(7);
    sa_in.sin_addr.s_addr = htonl(0x7F000001); /* 127.0.0.1 */
    if (bind(sd, (const struct sockaddr*) &sa_in, sizeof(sa_in)) == -1) {
        printf("bind not functioning properly\n");
        return 1;
    }
    if (listen(sd, SOMAXCONN) == -1) {
        printf("listen not functioning properly\n");
        return 1;
    }
    printf("Await connection...\n");
    if ((client_sd = accept(sd, (struct sockaddr*) &client_sa_in, &sl)) == -1) {
        printf("accept not functioning properly\n");
        return 1;
    }
    printf("Connected\n");
    printf("Echoing until receiving '@'\n");
    do
    {
        if ((nread = recv(client_sd, (void *)buf, sizeof(buf), 0)) == -1) {
            printf("recv not functioning properly\n");
            return 1;
        }
        if (send(client_sd, (const void*)buf, nread, 0) == -1) {
            printf("send not functioning properly\n");
            return 1;
        }
    }
    while (buf[0] != '@');
    printf("Closing down\n");
    (void) shutdown(client_sd, SHUT_RDWR);
    (void) close(client_sd, SHUT_RDWR);
    (void) shutdown(sd, SHUT_RDWR);
    (void) close(sd, SHUT_RDWR);
    return errors;
}

