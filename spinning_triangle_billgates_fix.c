#include <stdio.h>
//#include <unistd.h>
#include <windows.h>
#include <math.h>

#define PI 3.14159265358979323846

int main()
{
  // fix encoding son!
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
  
  int s = 2;
  int width = 20*s;
  int height = 10*s;

  float angle = 0.0;
  for (;;) {
  float step = 2.0f * PI / 3.0f;

  float x1 = cosf(angle + step*0)*width *0.5 + width*0.5;
  float y1 = sinf(angle + step*0)*height*0.5 + height*0.5;
  float x2 = cosf(angle + step*1)*width *0.5 + width*0.5;
  float y2 = sinf(angle + step*1)*height*0.5 + height*0.5;
  float x3 = cosf(angle + step*2)*width *0.5 + width*0.5;
  float y3 = sinf(angle + step*2)*height*0.5 + height*0.5;

  int r1 = 173, g1 = 216, b1 = 230;
  int r2 = 255, g2 = 182, b2 = 193;
  int r3 = 173, g3 = 218, b3 = 232;
  for (int y = 0; y < height; ++y) {
    float detA = (x1 - x3)*(y2 - y3) - (x2 - x3)*(y1 - y3);
    for (int x = 0; x < width; ++x) {
      //float detA = (x1 - x3)*(y2 - y3) - (x2 - x3)*(y1 - y3); 
      float u1 = (y2 - y3)*(x - x3)/detA - (x2 - x3)*(y - y3)/detA;
      float u2 = (x1 - x3)*(y - y3)/detA - (y1 - y3)*(x - x3)/detA;
      float u3 = 1 - u1 - u2;
      if (!(0 <= u1 && u1 <= 1.0 && 0 <= u2 && u2 <= 1.0 && 0 <= u3 && u3 <= 1.0)) {
        printf(" ");
        continue;
      }
      int r = u1*r1 + u2*r2 + u3*r3;
      int g = u1*g1 + u2*g2 + u3*g3;
      int b = u1*b1 + u2*b2 + u3*b3;
      printf("\033[38;2;%d;%d;%dm█", r, g, b);
    }
    printf("\n");
  }
  printf("\033[%dA", height);
  printf("\033[%dD", width);
  printf("\033[0m");

  angle += 0.25;
  Sleep(16);
  //usleep(16*1000);
  }
  printf("\033[0m\n");
  return 0;
}
