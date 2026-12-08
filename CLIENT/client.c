//A Quality product from SAGOC solutions
//Author :Sri Adithyaa M
#include<stdio.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<pthread.h>
#include<string.h>
#include<stdbool.h>
#include<unistd.h>
#include<termios.h>

pthread_mutex_t msg_lock=PTHREAD_MUTEX_INITIALIZER;


int str_count=0;
char msg[1000];
void* print_recieved_data(void * args);
void thread_of_recv(int sock_fd);
void print_string()
{
	for(int i=0;i<str_count;i++)
	{
		printf("%c",msg[i]);
	}
}
void* print_recieved_data(void* args)
{
        int sock_fd=(int)(intptr_t)(args);
        char buffer[1024];
        while(true)
        {
        int size =recv(sock_fd,buffer,1024,0);
        if(size>0)
        {
        buffer[size]='\0';
        }
        if(size<=0)
        {
                break;
        }
	printf("\r\033[2K");
	printf("\r");
        printf("\n%s\n",buffer);
		if(str_count!=0)
		{
			pthread_mutex_lock(&msg_lock);
			print_string();
			pthread_mutex_unlock(&msg_lock);
		}
        }
	close(sock_fd);
}
void thread_of_recv(int sock_fd)
{
        pthread_t id;
        pthread_create(&id,NULL,print_recieved_data,(void*)(intptr_t)(sock_fd));
}
int main()
{



//socket programming starts here
	char *ip="10.1.67.152";

	struct sockaddr_in address;
	address.sin_family=AF_INET;
	address.sin_port=htons(3333);
	inet_pton(AF_INET,ip,&address.sin_addr.s_addr);

	int sock_fd=socket(AF_INET,SOCK_STREAM,0);

	int result=connect(sock_fd,(struct sockaddr *)(&address),sizeof address);
	char name[25];
	printf("enter your name to connect to the server: ");
	scanf(" %[^\n]",name);
	getchar();

//manual settings
	struct termios old, New;
	tcgetattr(STDIN_FILENO, &old);
	New = old;
	New.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &New);
//end of manual settings


	if(result==0)
	{
	printf("server connected succesfully\n");
	}
	else
	{
	printf("server is in Sleep state/n");
	return 0;
	}
	printf("IMPORTANT NOTE:\n");
	printf("kindly exit properly uning exit other wise your terminal input will have undefined behaviour\n");
	char buffer[1024];
	int len=strlen(name);
	name[len]=' ';
	name[len+1]=':';
	name[len+2]='\0';
	thread_of_recv(sock_fd);
	
	char *tmp=" joined the room\n";	
	strcpy(buffer,name);
	strcat(buffer,tmp);
	send(sock_fd,&buffer,strlen(buffer),0); 
	
	printf("\ntype (exit) to close the application \n");
	printf("enter your message: ");
	while(true)
	{
	printf("\t");
	str_count=0;
	char ch;
		while(true)
		{
		    char ch = getchar();

			    if(ch == '\n')
			    {   printf("\n");
				break;
			    }

		    	if(ch==127||ch==8)
    			{
		        if(str_count > 0)
        		{
		            str_count--;
            			msg[str_count] = '\0';
		            printf("\b \b");
		            fflush(stdout);
        		}
    			}
		    else if(str_count < sizeof(msg)-1)
		    {
		        msg[str_count++] = ch;
		        msg[str_count] = '\0';

		        printf("%c",ch);
		        fflush(stdout);
		    }
		}
		msg[str_count]='\0';
		if(strcmp(msg,"exit")==0)
		{
			tcsetattr(STDIN_FILENO, TCSANOW, &old);
			break;
		}
	strcpy(buffer,name);
	strcat(buffer,msg);
	result=send(sock_fd,&buffer,strlen(buffer),0);
		if(result<0)
		{
			printf("\nserver was not responding please try again later\n");
			break;
		}
	}
	close(sock_fd);
	return 0;
}
//sri's style of code

