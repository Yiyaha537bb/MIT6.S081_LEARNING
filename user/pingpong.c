#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int 
main(int argc, char *argv[])
{
    int pid;
    char buf1[16];
    
    int p1[2];
    int p2[2];
    pipe(p1);
    pipe(p2);
    pid = fork();

    if(pid != 0)
    {
        //parent logic
        close(p1[0]);
        close(p2[1]);

        buf1[0] = 'A';

        write(p1[1], "A", 1);
        close(p1[1]);

        if(read(p2[0], buf1, 1) == 1)
        {
            printf("%d: received pong\n", getpid());
        }
        close(p2[0]);
        
        
        wait((int *)0);
        exit(0);
    }
    else
    {
        //child logic
        close(p1[1]);
        close(p2[0]);
        
        if(read(p1[0], buf1, 1) == 1)
        {
            printf("%d: received ping\n", getpid());
        }
        write(p2[1], buf1, 1);

        close(p1[0]);
        close(p2[1]);
        exit(0);
    }
    
}
