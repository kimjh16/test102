#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "sparseMatrix.h"

int main() {
	srand(time(NULL)); 
	sparseMatrix* sm1 = createSparseMatrix(10, 10);

	for (int i = 0; i < 20; i++) {
		int r = rand() % 10; 
		int c = rand() % 10; 
		int v = rand() % 100 + 1; 

		addElementSparseMatrix(sm1, r, c, v);
	}
	printf("희소행렬 입니다\n");
	printSparseMatrix(sm1);

	int count;
	sparseMatrix* trans = transSparseMatrix(sm1, &count);

	printf("\ntranspose 직후\n\n");
	printf("전치행렬 입니다\n");
	printSparseMatrix(trans);
	printf("데이터 이동 횟수: %d\n", count);

	destroySparseMatrix(sm1);
	destroySparseMatrix(trans);
}
