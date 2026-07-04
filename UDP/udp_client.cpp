#include<iostream>
#include<sys/socket.h>
#include<string>
#include<cstring>
#include<netinet/in.h>
#include<unistd.h>
#include<arpa/inet.h>

using namespace std;

int main()
{
    int client_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if(client_socket == -1)
    {
        cout<<"Socket creation failed"<<endl;
        return -1;
    }

    sockaddr_in server_address;
    memset(&server_address, 0x0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);


    char buffer[1024];
    memset(buffer,0x0,sizeof(buffer));

    // sendto(socket, data, size, flags, &destination_address, destination_size)
    string message = "Hello from UDP Client!";
    sendto(client_socket, message.c_str(), message.size(), 0, (sockaddr*)&server_address, sizeof(server_address));

    // recvfrom(socket, buffer, buffer_size, flags, &sender_address, &sender_size)
    /* in client code last two paramters NULL */
    int bytes_rec = recvfrom(client_socket, buffer, sizeof(buffer), 0, NULL, NULL);

    if(bytes_rec == -1)
    {
        cout<<"Receiving failed"<<endl;
        close(client_socket);
        return -1;
    }

    cout<<"Server says :"<<buffer<<endl;

    close(client_socket);
}