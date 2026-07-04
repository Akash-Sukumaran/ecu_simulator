#include<iostream>
#include<string>
#include<cstring>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>    // new one
#include<unistd.h>

using namespace std;

#define HELLO_CLIENT "Hello from CLIENT!!"

int main()
{
    /* create client socket */
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(client_socket == -1)
    {
        cout<<"Socket creation failed"<<endl;
        return -1;
    }
    
    cout<<"Socket created"<<endl;

    /* Good. Now configure the server address you want to connect to: */
    sockaddr_in server_address;
    memset(&server_address, 0x0, sizeof(server_address));

    /*
    Client needs to know exactly where to connect. Server just listens on all interfaces.
    inet_pton() — three parameters:
        AF_INET — IPv4
        "127.0.0.1" — the IP string to convert
        &server_address.sin_addr — where to store the converted binary result
    */

    server_address.sin_family = AF_INET;
    server_address.sin_port   = htons(8080);

    /* Notice the difference from server side
        server_address.sin_addr.s_addr = INADDR_ANY;  accept from any IP
        inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr); // connect to specific IP
        */
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    /* Client has not bind(), listen() or accept() 
       Client connects directly   
    */

    /* connect() — this is where the TCP 3-way handshake happens from the client side: */

    /* Client sends SYN      →  Server
       Client receives SYN-ACK ← Server
       Client sends ACK      →  Server
       connect() returns successfully
    */

    int connect_return = connect(client_socket, (sockaddr*)&server_address, sizeof(server_address));

    if(connect_return == -1)
    {
        cout<<"Connection failed"<<endl;
        close(client_socket);
        return -1;
    }

    cout<<"Connected to Server!!"<<endl;

    /* Nothing new here — exact same send() and recv() you already used in the server. Only difference:
        Server flow:
            recv() first → then send()
        Client flow:
            send() first → then recv()
    */

    string message = HELLO_CLIENT;
    send(client_socket, message.c_str(), message.size(), 0);
    cout<<"Message send"<<endl;

    char buffer[1024];
    memset(&buffer, 0x0, sizeof(buffer));

    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if(bytes_received == -1)
    {
        cout<<"Recv failed"<<endl;
        close(client_socket);
        return -1;
    }

    cout<<"Server says: "<<buffer<<endl;

    close(client_socket);

    return 0;
}