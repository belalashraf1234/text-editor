#include <unistd.h>
#include <termios.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <errno.h>

#define CTRL_KEY(K)  ((K) & 0x1f)


struct  termios orgi_termios;
void die(const char *s) {
    perror(s);
    exit(EXIT_FAILURE);
}
void disableRawMode(){
 if(   tcsetattr(STDERR_FILENO,TCSAFLUSH,&orgi_termios)==-1){
        die("tcsetattr");
    }
 }




void enableRawMode(){
    
    tcgetattr(STDERR_FILENO,&orgi_termios);
    atexit(disableRawMode);
    
    struct termios raw = orgi_termios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &=~(OPOST);
    raw.c_lflag &=~(ECHO|ICANON|ISIG|IEXTEN);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 5;
  if(  tcsetattr(STDERR_FILENO,TCSAFLUSH,&raw)== -1){
        die("tcsetattr");
    }
    
    
    
}   
int main(int argc, char *argv[]) {
    enableRawMode();
    char c;
    while (1) {
        if (read(STDIN_FILENO, &c, 1) ==- 1&&errno != EAGAIN)
        {
            die("read");
        }
        
        if(iscntrl(c)){
            printf("%d\r\n", c);
        }
        else {
            printf("%d ('%c')\r\n", c, c);
        }
        if(c == CTRL_KEY('q')) {
            break;
        }
    }
    return 0;
}