#include <unistd.h>
#include <termios.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <sys/ioctl.h>

#define CTRL_KEY(K)  ((K) & 0x1f)

//data
typedef struct editorConfig {
struct  termios orgi_termios;

} EditorConfig;

EditorConfig E;



/* terminal */

void die(const char *s) {
    perror(s);
    exit(EXIT_FAILURE);
}
void disableRawMode(){
 if(   tcsetattr(STDERR_FILENO,TCSAFLUSH,&E.orgi_termios)==-1){
        die("tcsetattr");
    }
 }




void enableRawMode(){
    
    tcgetattr(STDERR_FILENO,&E.orgi_termios);
    atexit(disableRawMode);
    
    struct termios raw = E.orgi_termios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &=~(OPOST);
    raw.c_lflag &=~(ECHO|ICANON|ISIG|IEXTEN);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 5;
  if(  tcsetattr(STDERR_FILENO,TCSAFLUSH,&raw)== -1){
        die("tcsetattr");
    }
    
    
    
}   

char editorReadKey(){ 
    char c;
    int nread;
    while ((nread = read(STDIN_FILENO, &c, 1)) == -1 ){ 
        if (nread == -1 && errno != EAGAIN) { 
        die("read");
    }
   
  
    return c;
}

}
// input
void editorProcessKeypress() {
    char c = editorReadKey();
    
    switch (c)
    {
    case CTRL_KEY('q') :
    write(STDOUT_FILENO, "\x1b[2J", 4); 
    write(STDOUT_FILENO, "\x1b[H", 3);
       exit(0);
        break;
    
    }
}
//output
void editorDrawRows(){
    for (int y = 0; y < 24; y++) {
        write(STDOUT_FILENO, "~\r\n", 3);
    }
}
void editorRefreshScreen() {
    write(STDOUT_FILENO, "\x1b[2J", 4); 
    write(STDOUT_FILENO, "\x1b[H", 3);
    editorDrawRows();
    write(STDOUT_FILENO, "\x1b[H", 3);
}
int main(int argc, char *argv[]) {
    enableRawMode();
    char c;
    while (1) {
        editorRefreshScreen();
        editorProcessKeypress();
    }
    return 0;
}