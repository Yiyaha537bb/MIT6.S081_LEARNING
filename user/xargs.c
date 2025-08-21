#include "kernel/types.h"
#include "user/user.h"
#include "kernel/param.h"


int 
main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(2, "error\n");
        exit(1);
    }
    
    char *argv_cmd[MAXARG];
    int base = 0;
    argv_cmd[base++] = argv[1];
    for(int i = 2; i < argc; i++)
    {
        argv_cmd[base++] = argv[i];
    }

    char line[512];
    int idx = 0;
    char c;
    int n;

    while((n = read(0, &c, 1)) == 1)
    {
        if(c == '\n')
        {
            line[idx] = '\0';
            if(idx > 0)
            {
                if(base + 1 >= MAXARG)
                {
                    fprintf(2, "xargs: too many args\n");
                    exit(1);
                }
                argv_cmd[base] = line;
                argv_cmd[base + 1] = 0;

                int pid = fork();
                if(pid == 0)
                {
                    exec(argv[1], argv_cmd);
                    fprintf(2, "exec %s failed\n", argv[1]);
                    exit(1);
                }
                wait(0);
            }
            idx = 0;
        }
        else{
            if(idx + 1 >= sizeof(line))
            {
                fprintf(2, "xargs: too many args\n");
                exit(1);
            }
            line[idx++] = c;
        }
    }
    if (idx > 0) {
        line[idx] = '\0';
        if (base + 1 >= MAXARG) {
            fprintf(2, "xargs: too many args\n");
            exit(1);
        }
    argv_cmd[base]   = line;
    argv_cmd[base+1] = 0;

    int pid = fork();
    if (pid == 0) {
      exec(argv[1], argv_cmd);
      fprintf(2, "exec %s failed\n", argv[1]);
      exit(1);
    }
    wait(0);
  }
  exit(0);
}

