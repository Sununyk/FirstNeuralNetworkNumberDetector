#include "network_functions.h"

int max_el(matrix& mat)
{
	double max = mat(0, 0);
	int index = 0;
	for (int i = 0; i <  mat.get_num_of_row(); i++)
	{
		for (int j = 0; j < mat.get_num_of_col(); j++)
		{
			if (max < mat(i, j))
			{
				max = mat(i, j);
				index = i;
			}
		}
	}
	return index;
}