#include<stdlib.h>
#include<stdio.h>
#include<getopt.h>


int readArguments(int argc, char** argv, int state){

	static struct option longoption[] = {
		{"host", 0, 0, 'h'},
		{"port", 0, 0, 'p'},
		{"version", 0, 0, 'v'},
		{NULL, NULL, NULL, NULL}
	};

	int c;
	int index;
	const char* shortarg = "h:p:v";
	while (( c = getopt_long(argc, argv, shortarg, longoption, &index)) != EOF){

		switch(c){
		case 'v':
			printf("version 0.0.0.\n");
			return 2;
		case 'a':
			break;
		case 'r':
			break;
		case 't':
			break;
		}

	}

	return 1;
}
