#include <assert.h>
#include <string.h>
int main(void){
 unsigned char a[9],b[9]={0,1,2,3,4,5,6,7,8};
 assert(memset(a,0xaa,sizeof a)==a);assert(a[0]==0xaa&&a[8]==0xaa);
 assert(memcpy(a,b,sizeof a)==a);assert(memcmp(a,b,sizeof a)==0);
 a[8]=255;assert(memcmp(a,b,sizeof a)>0);assert(memcmp(b,a,sizeof a)<0);
 assert(memcmp(a,b,8)==0);assert(memcmp(a,b,0)==0);return 0;
}
