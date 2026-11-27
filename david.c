                                                                 #
                                                             #define \
                                                         _POSIX_C_SOURCE \
                                                              200809L
                                                         #include <math.h>
                                                        # include  <time.h>
                                                       #  include  <stdio.h>
                                                     #   include    <signal.h>
                                                    #    include     <stdlib.h>
                                                  #      include       <unistd.h>
                                                 #      include      <sys/ioctl.h>
                                               static volatile sig_atomic_t  running
                                              =    1;     static    void     stop(int
                                            signal_number)    {    (void)signal_number;
running = 0; } static int on_star(double x, double y) { double side  = fabs(x) * sqrt(3.0); double up = fmax(y, (side - y) /  2.0);
  double down = fmax(-y, (side + y) / 2.0); return (up >= 17.6 && up <= 20.75) || (down >= 17.6 && down <= 20.75); } static  void
   draw(int columns, int  rows, double  angle) {  double scale  = fmin(1.0,  fmin(columns /  37.0, rows  / 21.0));  int width  =
     (int)ceil(37 * scale); int  height = (int)ceil(21  * scale); int  left = (columns -  width) / 2  + 1; int  top = (rows  -
      height) /  2  +  1;  double  projection  =                                   fabs(cos(angle));   static    const    int
        bits[4][2] = {{1, 8}, {2, 16}, {4, 32},                                     {64, 128}};  for (int  row =  0; row  <
               height; ++row) { printf(                                              "\033[%d;%dH" , top + row, left); for
           (int col = 0; col < width;  ++col)                                         { unsigned int mask = 0; for  (int
            dy = 0; dy < 4; ++dy) { double y                                           = (4  * row  + dy  + 0.5  - 2  *
              height) / scale; for (int  dx                                             = 0; dx < 2; ++dx) { double x
               = (2  * col  + dx  + 0.5  -                                               width) / scale;  int lit  =
                 projection  *  scale   <                                                 0.025 ? (2 * col + dx ==
                  width  &&  fabs(y)  <=                                                   41.5)  :  on_star(x  /
                    projection,  y);  if                                                   (lit)    mask     |=
                     bits[dy][dx]; }  }                                                     if (mask  == 0)  {
                    putchar(  ' '  );  }                                                   else { unsigned  int
                  ch =  0x2800  +  mask;                                                   putchar(0xe0 | (ch  >>
                 12));   putchar(0x80   |                                                 ((ch  >>   6)  &   63));
               putchar(0x80 | (ch &  63));                                               } } } fflush(stdout); } int
                     main(void) { if                                                    (!isatty(STDOUT_FILENO))    {
                         fputs(

         "Run this program in a terminal.\n" ,                                       stderr);   return   EXIT_FAILURE;   }
        struct   sigaction   action   =    {0};                                            action.sa_handler = stop;
            sigemptyset(&action.sa_mask);                                          sigaction(SIGINT,     &action,      NULL);
     sigaction(SIGTERM, &action, NULL);  const struct  timespec pause  = {.tv_nsec =  33333333}; struct  timespec start,  now;
   clock_gettime(CLOCK_MONOTONIC, &start); int columns = 0, rows = 0; fputs( "\033[?1049h\033[?25l" , stdout); while (running) {
  struct winsize size =  {0}; ioctl(STDOUT_FILENO, TIOCGWINSZ,  &size); int next_columns  = size.ws_col ?  size.ws_col : 80;  int
next_rows = size.ws_row ?  size.ws_row : 24; if  (columns != next_columns ||  rows != next_rows) {  columns = next_columns; rows  =
                                            next_rows; fputs(  "\033[2J" ,  stdout);  }
                                              clock_gettime(CLOCK_MONOTONIC,   &now);
                                               double  seconds   =   (now.tv_sec   -
                                                 start.tv_sec)  +  (now.tv_nsec  -
                                                  start.tv_nsec)     *      1e-9;
                                                    draw(columns, rows, seconds
                                                     * 0.9); nanosleep(&pause,
                                                       NULL);    }    fputs(
                                                            "\033[?25h"
                                                          "\033[?1049l" ,
                                                             stdout);
                                                             return  0
                                                                 ;
                                                                 }
