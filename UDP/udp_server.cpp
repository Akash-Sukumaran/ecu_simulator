#include<iostream>
#include<sys/socket.h>
#include<string>
#include<cstring>
#include<netinet/in.h>
#include<unistd.h>

using namespace std;

/** 
 * 
 * 
 * nc -u 127.0.0.1 8080
 * while using netcat for UPD there is "-u"
 * 
*/

int main()
{
    /* create socket */
    int server_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if(server_socket == -1)
    {
        cout<<"Socket creation failed"<<endl;
        return -1;
    }
    cout<<"Socket created successfully"<<endl;

    /* configure server details */
    sockaddr_in server_address;
    memset(&server_address, 0x0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port   = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    /* Bind the socket with address */
    if(bind(server_socket, (sockaddr*)&server_address, sizeof(server_address)) == -1)
    {
        cout<<"Binding failed"<<endl;
        close(server_socket);
        return -1;
    }

    cout<<"Server bounded successfully"<<endl;

    sockaddr_in client_address;
    socklen_t client_size = sizeof(client_address);
    char buffer[1024];
    memset(buffer,0x0,sizeof(buffer));
    /* Start receive */
    
    // recvfrom(socket, buffer, buffer_size, flags, &sender_address, &sender_size)

    int bytes_received = recvfrom(server_socket, buffer, sizeof(buffer), 0, (sockaddr*)&client_address, &client_size);
    if(bytes_received == -1)
    {
        cout << "Receive failed" << endl;
        close(server_socket);
        return -1;
    }
    cout << "Client says: " << buffer << endl;

    string response_buffer = "HI from Server";
    /* Send response to Client */
    // sendto(socket, data, size, flags, &destination_address, destination_size)
    sendto(server_socket, response_buffer.c_str(), response_buffer.size(), 0, (sockaddr*)&client_address, client_size);

    close(server_socket);

    return 0;
}