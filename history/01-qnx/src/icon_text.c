#include <stdio.h>
#include "ui.h"
/* Standard line I/O only. No unsupported ANSI escape or guessed ICON F keys. */
int text_command(char *line, int size)
{
 int c;
 if (!fgets(line,size,stdin)) return 0;
 if (!line[0]) return 1;
 { int i; i=0; while(line[i] && line[i]!='\n') ++i;
   if(!line[i]) while((c=getchar())!='\n' && c!=EOF) ; }
 return 1;
}
