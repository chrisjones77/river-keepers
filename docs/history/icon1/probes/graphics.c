/* UNQUALIFIED Quantum C probe. Uses upstream mmcolour's screen lookup.
 * Draws in existing 640x240 monochrome mode only; never changes PPI/palette.
 * Back up the framebuffer before writing, restore after one Return.
 * Needs a permitted compiler and native review before running. */
unsigned char saved[19200];
main()
{
 unsigned *w;
 unsigned char *p;
 unsigned seg;
 int i, y;
 if (!(io_in(0xF983) & 4)) return 1;
 set_extra_segment(0);
 w = 0x182; seg = @w;
 w = 0x180; w = @w + 0x62;
 set_extra_segment(seg); seg = @w; set_extra_segment(seg);
 p = 0;
 for (i=0;i<19200;++i) saved[i] = @p++;
 for (y=30;y<210;++y) {
  p = y*80+10;
  for(i=0;i<60;++i) @p++ = (y==30 || y==209 || i==0 || i==59) ? 255 : 0;
 }
 getchar();
 p = 0;
 for(i=0;i<19200;++i) @p++ = saved[i];
 return 0;
}
