#include<iostream>
#include<string>    // message handling
#include<cstring>   // memset, memcpy
#include<sys/socket.h>  // socket
#include<netinet/in.h>  // sockaddr_in
#include<unistd.h>      // closing socket

#define SERVER_ACK_RESPONSE "Message Received!"

/* TO TEST WIHTOUT CLIENT CODE
    use nc 127.0.0.1 8080
    nc -> netcat
    It's a command line networking tool available on Linux. 
    Think of it as a raw TCP/UDP terminal — it can connect to any IP and port, 
    send raw text, and receive responses. No protocol on top, 
    just raw socket communication.
*/

/*
STREAM   -> TCP
DATAGRAM -> UDP
*/

/*
socket() is a system call that creates a socket and
returns a file descriptor — just a number that 
represents your socket. Same concept as a file handle in C.

PARAMETERS:
    domain  : AF_INET -> using IPv4
    type    : SOCK_STREAM -> Means TCP, SOCK_DGRAM -> UDP
    protocol: 0 -> automatically choose right protocol, for
              SOCK_STREAM will pick TCP only
*/

/*
sin_port = htons(8080) — set port to 8080. htons() means 
Host TO Network Short — it converts the port number from
your machine's byte order to network byte order
 (big endian). Network always uses big endian. 
*/

/*
bind() attaches your socket to the address and port you just configured.
*/

using namespace std;

int main()
{
    /* bind()   → server gets an address
       listen() → server opens the door and starts queuing visitors
       accept() → server actually lets one visitor in (next step)
    */

    /* create the server socket
       Creating a TCP socket using IPv4 */
    /* this returns socket_fd, file descriptor */
    int server_socket = socket(AF_INET,SOCK_STREAM,0);

    if(server_socket == -1)
    {
        std::cout<<"Socket creation failed"<<std::endl;
        return -1;
    }

    std::cout<<"Socket created"<<std::endl;

    /* Bind the socket to a port */
    sockaddr_in server_address; // holds the address configuration
    memset(&server_address, 0x0, sizeof(server_address));

    server_address.sin_family = AF_INET;    // same as socket creation, telling it we're using IPv4.
    server_address.sin_port   = htons(8080);    // htons Converts port to network byte order.
    server_address.sin_addr.s_addr = INADDR_ANY; // accept connections on any IP

    /*
    (sockaddr*)&server_address — your address config, 
    cast to generic sockaddr* pointer. bind() accepts
    a generic address pointer because it works with both IPv4 and IPv6.
    */
    int bind_return = bind(server_socket, (sockaddr*)&server_address, sizeof(server_address));

    if(bind_return == -1)
    {
        std::cout<<"Binding failed"<<std::endl;
        /*
        notice that on failure we close the socket before returning. 
        This is important — if you don't close it, the port stays occupied. 
        Same concept as freeing memory before exiting
        */
        close(server_socket);
        return -1;
    }

    std::cout<<"Socket bound to port 8080"<<std::endl;

    /*
    After binding, the socket knows its address and port. 
    But it's still not accepting connections yet. 
    listen() puts it in waiting mode — like a server opening its doors.
    */
   
    /* second argumen 5 here is , this is the backlog
       how many clients can wait in queue before the server accepts them.
       If 5 clients connect at the same time and server is busy, 
       5 of them can wait. 6th gets rejected.
    */
    int listen_return = listen(server_socket, 5);

    if(listen_return == -1)
    {
        std::cout<<"Listen failed"<<std::endl;
        close(server_socket);
        return -1;
    }
    
    std::cout<<"Server listening to port 8080..."<<std::endl;

    /* This is where the TCP 3-way handshake actually happens. 
       When a client tries to connect, accept() completes the handshake 
       and gives you a new socket specifically for that client.
    */

    sockaddr_in client_address;
    socklen_t   client_size = sizeof(client_address);

    /* Three parameters:
        server_socket — your listening socket
        (sockaddr*)&client_address — OS fills this with the client's IP and port automatically
        &client_size — size of the address struct
    */
    int client_socket = accept(server_socket, (sockaddr*)&client_address, &client_size);

    if(client_socket == -1)
    {
        cout << "Accept failed" << endl;
        close(server_socket);
        return -1;
    }

    std::cout<<"Client connected!"<<std::endl;

    /* will hold incoming data */
    char buffer[1024];
    memset(&buffer,0x0,sizeof(buffer));

    /* Now receive the data */

    /* recv() — four parameters:
        client_socket — receive from this specific client
        buffer — put data here
        sizeof(buffer) — maximum bytes to read
        0 — flags, we pass 0 for default behavior
    */
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);

    if(bytes_received == -1)
    {
        std::cout<<"Recv failed"<<std::endl;
        close(client_socket);
        close(server_socket);
        return -1;
    }

    std::cout<<"Client Says: "<< buffer <<std::endl;

    /* Send Response */

    /* send() — four parameters:
        client_socket — send to this client
        response.c_str() — convert C++ string to raw char* — because send() works with raw bytes
        response.size() — how many bytes to send
        0 — flags
    */

    string response = SERVER_ACK_RESPONSE;
    send(client_socket, response.c_str(), response.size(), 0);
    std::cout<<"Response Send"<<std::endl;

    /* always close client first, then server. Clean shutdown. */
    close(client_socket);
    close(server_socket);

    return 0;
}
