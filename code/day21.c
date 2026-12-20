#include<stdio.h>
//数组版 
int my_strlen( char s[])
{
	int i=0;
	while(s[i] !='\0')
	{
		i++;
	}
	return i;
 }  
 void my_strcpy(char d[], char s[]) {
    int i = 0;                  
    while (s[i] != '\0') {
        d[i] = s[i];         // 空2、空3：把 s 的第 i 个字符，放到 d 的哪个位置？
        i++;
    }
    d[i] = '\0';                // 空4：别忘了给 d 结尾
}

/*int main() {
    char buf[20];
    my_strcpy(buf, "hello");
    	printf("%d ",my_strlen("hello"));
    printf("%s\n", buf);
    return 0;
}*/
//指针版





int my_strlen_p(char*s)
{
	int n=0;
	while(*s != '\0')
	{
		n++;
		s++;
	}
	return n;
	
 } 
 
 void my_strcpy_p(char*d,char*s)
 {
 	while(*s !='\0')
 	{
 		*d=*s;
 		d++;
 		s++;
	 }
	 *d='\0';
 }
 
 
 
 int main() {
    printf("%d\n", my_strlen_p("hello"));   // 5
char buf2[20];
my_strcpy_p(buf2, "world");
printf("%s\n", buf2);                   // world
}
    
    
