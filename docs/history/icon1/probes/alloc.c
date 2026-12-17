#include <stdio.h>
main(){unsigned a,b,c;a=alloc_segment(1);b=alloc_segment(1);c=alloc_segment(80);printf("SEG %u %u %u gap=%u\n",a,b,c,b-a);free_segment(c);free_segment(b);free_segment(a);return 0;}
