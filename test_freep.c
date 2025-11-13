#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	char *s;
	s = malloc(4);
	s[0] = 'a';
	s[1] =  'b';
	s[2] = 'c';
	s[3] = '\0';
	
	char *p = s + 2;
	printf("p:%p(%c)\n", p, *p);
	free(s);/////////////////////
	printf("p:%p(%c)\n", p, *p);
	return (0);
}
