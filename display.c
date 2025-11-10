#include <unistd.h>
#include <stdio.h>
#include <linux/limits.h>
#include <string.h>
#include <pwd.h>
#define MAX_L (int)(1e5)

char homedir[PATH_MAX];
char hostname[256];
char userid[256];
char hostinfo[PATH_MAX];
char temp[PATH_MAX];

int get_home_dir(char *home_dir, size_t t1)
{
    if (getcwd(home_dir, t1) == NULL)
    {
        return 0;
    }
    else
        return 1;
}

int check_subdir(char *home_dir, char *cwd, int l)
{
    //    check if the first l characters of both are same
    const int result = strncmp(home_dir, cwd, l);

    return (result == 0);
}
void get_relative_dir(char *rel_dir, char *cwd, int l)
{
    const int n = strlen(cwd);
    int idx = 0;
    for (int i = l; i < n; i++)
    {
        rel_dir[idx++] = cwd[i];
    }
    rel_dir[idx] = '\0';
}

void get_display(char *display)
{
    char cwd[PATH_MAX];
    char rel_dir[PATH_MAX];

    if (get_home_dir(homedir, sizeof(homedir)))
    {
        
        getcwd(cwd, sizeof(cwd));
        if (check_subdir(homedir, cwd, sizeof(homedir)))
        {
            // now remove the same part

            get_relative_dir(rel_dir, cwd, sizeof(homedir));
            
            char temp[256] = "~";
            strcat(temp, rel_dir);
            strcpy(rel_dir, temp);

            
        }
        else
        {
            // relative directory would be the same as cwd;
             strcpy(rel_dir, cwd);

        }

        // now get the display pattern
        snprintf(display, MAX_L, "<%s@%s:%s>", userid, hostname, rel_dir);
    }

    else
    {
        printf("ERROR getting home_dir");
    }
}

int main()
{
    // getting the home directory defined to be the
    gethostname(hostname, sizeof(hostname));
    getlogin_r(userid, sizeof(userid));
    // printf("%s\n, ", hostinfo);

    char display[PATH_MAX];

    // starting with clearing the screen
    printf("\e[1;1H\e[2J");
    while (1)
    {
        get_display(display);
        printf("%s", display);
        //   wait for prompt()
        char line[256];
        int i;
        if (fgets(line, sizeof(line), stdin))
        {
            if (1 == sscanf(line, "%d", &i))
            {
                /* i can be safely used */
            }
        }
    }
}