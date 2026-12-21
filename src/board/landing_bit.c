#include "bitboards.h"

// Bit of the cell where a piece dropped in `col` would land.
// Returns 0 if the column is full or out of range.
bb	landing_bit(bb all, int col)
{
	bb	column;

	if (col < 0 || col > 6)
		return ((bb)0);
	column = (bb)0x3F << (7 * col);
	return ((all + ((bb)1 << (7 * col))) & column);
}
