#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define READEND 0
#define WRITEEND 1
#define TOTALNUMS 35

void child(int *pl);

int 
main(int argc, char *argv[])
{
    int p[2];
    pipe(p);

    if(fork() == 0)
    {
        child(p);
    }
    else
    {
        close(p[READEND]);
        for(int i = 2; i < TOTALNUMS + 1; i++)
        {
            write(p[WRITEEND], &i, sizeof(int));
        }
        close(p[WRITEEND]);
        wait(0);
    }
    exit(0);
}

void 
child(int *pl)
{
    int n;
    close(pl[WRITEEND]);
    if(read(pl[READEND], &n, sizeof(int)) == 0)
    {
        exit(0);
    }
    
    int pr[2];
    pipe(pr);
    int prime;

    
    if(fork() == 0)
    {
        child(pr);
    }
    else
    {
        close(pr[READEND]);
        printf("prime %d\n", n);
        prime = n;
        while(read(pl[READEND], &n, sizeof(int)) != 0)
        {
            if(n % prime != 0)
            {
                write(pr[WRITEEND], &n, sizeof(int));
            }
        }
        close(pr[WRITEEND]);
        wait(0);
        exit(0);
        
    }
}