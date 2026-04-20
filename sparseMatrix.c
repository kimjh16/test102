#include <stdio.h>
#include <stdlib.h>

#include "sparseMatrix.h"

sparseMatrix* createSparseMatrix(int row, int col) {
	sparseMatrix* sm = (sparseMatrix*)malloc(sizeof(sparseMatrix));
	sm->row = row;
	sm->col = col;
	sm->list = createArrayList(row * col);

	return sm;
}

int addElementSparseMatrix(sparseMatrix* sm, int row, int col, int value) {
	int size;
	size = sizeArrayList(sm->list);

	return insertArrayList(sm->list, size,
		(elementArrayList) {
		row, col, value
	});
}
int printSparseMatrix(sparseMatrix* sm) {
	for (int i = 0; i < sizeArrayList(sm->list); i++) {
		elementArrayList item = getItemArrayList(sm->list, i);
		printf("(%d, %d, %d)\n", item.row, item.col, item.value);
	}
	return 1;
}

sparseMatrix* addSparseMatrix(sparseMatrix* sm1, sparseMatrix* sm2) {
	sparseMatrix* smResult = createSparseMatrix(sm1->row, sm1->col);

	for (int i = 0; i < sizeArrayList(sm1->list); i++) {
		elementArrayList nonZeroOfSM1 = getItemArrayList(sm1->list, i);

		int j;
		for (j = 0; j < sizeArrayList(sm2->list); j++) {
			elementArrayList nonZeroOfSM2 = getItemArrayList(sm2->list, j);

			if (nonZeroOfSM1.col == nonZeroOfSM2.col &&
				nonZeroOfSM1.row == nonZeroOfSM2.row) {

				insertArrayList(smResult->list, sizeArrayList(smResult->list),
					(elementArrayList) {
					nonZeroOfSM1.row,
						nonZeroOfSM1.col,
						nonZeroOfSM1.value + nonZeroOfSM2.value
				});
				break;
			}
		}

		if (j == sizeArrayList(sm2->list)) {
			insertArrayList(smResult->list, sizeArrayList(smResult->list), nonZeroOfSM1);
		}
	}

	return smResult;
}

sparseMatrix* transSparseMatrix(sparseMatrix* sm, int* count) {
	sparseMatrix* result = createSparseMatrix(sm->col, sm->row);
	int totalMoves = 0;
	for (int i = 0; i < sizeArrayList(sm->list); i++) {
		elementArrayList temp = getItemArrayList(sm->list, i);
		elementArrayList transposedItem = { temp.col, temp.row, temp.value };
		insertArrayList(result->list, sizeArrayList(result->list), transposedItem);

		totalMoves++; 
	}

	*count = totalMoves; 
	return result;
}

void destroySparseMatrix(sparseMatrix* sm) {
	destroyArrayList(sm->list);
	free(sm);
}