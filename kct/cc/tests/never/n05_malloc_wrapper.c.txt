/* NOTE 101 | KCT NEVER n05 | lemon.c line 89: the malloc wrapper with its dead guard */
static void *lemon_malloc(unsigned long nByte){
  if( nByte<0 ) return 0;
  return malloc( nByte + 16 );
}
long main() { return 0; }
