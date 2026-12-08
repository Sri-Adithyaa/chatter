// A Quality Product from SAGOC SOLUTIONS
//Author: Sri Adithyaa M
#include<stdio.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<string.h>
#include<pthread.h>
#include<stdbool.h>
#include<unistd.h>
#include<stdlib.h>
struct client_detail* accepting_clients(int server_socket);
void* print_recieved_data(void * args);
void accept_threader(int server_socket);
void thread_of_recv(struct client_detail * client);
void adjust_global_pointer(int adjust);
void broadcast_message(char * buffer,struct client_detail *client);
struct client_detail
{
	int c_fid;
	struct sockaddr_in socket_address;
	int counter;
};

struct client_detail *connected_clients[40];
int count=0;
struct client_detail* accepting_clients(int server_socket)
{
	struct sockaddr_in client;
	int clientSize=sizeof(struct sockaddr_in);
	int clientFd=accept(server_socket,(struct sockaddr *)(&client),&clientSize);

	struct client_detail * detail = malloc(sizeof(struct client_detail));
	detail->c_fid=clientFd;
	detail->socket_address=client;
	detail->counter=count;
	connected_clients[count++]=detail;
	return detail;
}
void adjust_global_pointer(int adjust)
{
	for(int i=adjust;i<count-1;i++)
	{
		connected_clients[i]=connected_clients[i+1];
	}

}
void* print_recieved_data(void* args)
{
	struct client_detail * client=(struct client_detail *)(args);
	char buffer[1024];
	while(true)
	{
	int size =recv(client->c_fid,buffer,1024,0);
	if(size>0)
	{
	buffer[size]='\0';
	}
	if(size<=0)
	{
		break;
	}
	printf("%s\n",buffer);
	broadcast_message(buffer,client);
	}
	adjust_global_pointer(client->counter);
	count--;
	close(client->c_fid);
	free(client);
}
void broadcast_message(char * buffer,struct client_detail *client)
{
	for(int i=0;i<count;i++)
	{
		if(connected_clients[i]->c_fid !=client->c_fid)
		{
			send(connected_clients[i]->c_fid,buffer,strlen(buffer),0);
		}
	}
}
void accept_threader(int server_socket)
{
	while(true)
	{
	struct client_detail * client =accepting_clients(server_socket);
	thread_of_recv(client);
	}
}
void thread_of_recv(struct client_detail * client)
{
	pthread_t id;
	pthread_create(&id,NULL,print_recieved_data,(void*)(client));
}
int main()
{
	struct sockaddr_in server;
	//char *ip="put your remote server ip";

	server.sin_family=AF_INET;
	server.sin_port=htons(3333);

	//uncomment the below if you have remote ip
	//inet_pton(AF_INET,ip,&server.sin_addr.s_addr);

	//if remote ip is used change INADDR_ANY to the ip (change to little endian before initializing )
	server.sin_addr.s_addr=INADDR_ANY;



	int server_socket=socket(AF_INET,SOCK_STREAM,0);



	int res=bind(server_socket,(struct sockaddr *)(&server),sizeof(struct sockaddr_in));
	if(res==0);
	{
		printf("server binded successfully...\n");
	}


	res=listen(server_socket,10);
	if(res==0)
	{
		printf("server started listening...\n");
	}


	accept_threader(server_socket);
	shutdown(server_socket,SHUT_RDWR);
}
//sri's style of code
