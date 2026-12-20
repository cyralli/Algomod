#include <stdio.h>

int main(void) {

	char varName[123]; // name can only go till 122 chars, this adds NULL
	int varValue;
		
	while (fscanf(stdin, "%122[^=]=", varName) == 1) { // reads until '='

		if (fread(&varValue, 4, 1, stdin) != 1) { // reads next 4 bytes
			fprintf(stderr, "Expected variable value, got EOF."); // if wrong, print error!
			return -1;
		}

		printf("Got variable %s with value %d.\n", varName, varValue);
	}
	// algodoo has quit, so we do the same
	return 0;
}
