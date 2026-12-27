# k-DNA
## Algorithm Design
### Dynamic programming formulation

If I read only the letters in the * columns, I get a string that appears in every sequence in the same order. In the example, it is ATCCAT. So maximizing the number of * columns is the same as finding the longest such string. I compute it with a Dynamic Programming table. 

### State space, recurrence, and computation order

The state space is a table which has multiply all (length of each sequence + 1) cells. Each cell is identified by its coordinates (i_0, …, i_(k-1)), where i_t is the number of letters of sequence t that are considered. The value of the cell is the maximum number of matched columns for these prefixes. The position of a cell in the 1D array is called its index.

To save memory, the table is stored as one dimension array instead of multi-dimensional array because a multi-dimensional array built with pointers needs extra memory for the pointer arrays. With 1D array, one malloc is enough. I made precompute stride[t], the distance in the array when coordinate t increases by 1, so the cell is at index the sum of i_t ∙ stride[t] over all t. Each cell stores a value of at most 75, so one byte per cell is enough.

The value of each cell is decided by three rules. If some coordinate is 0, the value is 0 because an empty prefix cannot be part of a matched column. If the last letters of all prefixes are the same, the value is the value of the diagonal cell + 1. Otherwise, the value is the maximum among the k neighbors, where each neighbor decreases only one coordinate by 1. In the array, the diagonal cell is at idx minus the sum of all strides, and the neighbor for sequence t is at idx – stride[t].

It uses five nested loops, one for each possible sequence. If k < 5, the unused sequences have length 0, so loops run only once and do not change the result. The loops visit the cells in increasing index order. Every neighbor and the diagonal cell have smaller coordinates, so its index is smaller and it is already computed before the current cell. The final answer is in the last cell, D[total-1].

### Traceback function

The traceback starts at the last cell and repeatedly moves back to the cell from which the current value was obtained, until every coordinate becomes 0.

If every sequence still has a letter left and the current letters of all k sequences are the same, the value came from the diagonal cell + 1. It stores a column with k letters and marks it with *, then decreases every coordinate by 1. Each diagonal step makes exactly one matched column, so the number of * marks equals D[total-1].

Otherwise (if there’s unmatched letter), the value was copied from the largest neighbor. It looks for a sequence i that still has a letter left and whose neighbor D[idx – stride[i]] has the same value as the current cell. It stores a column in which sequence i has its letter and every other sequence has a gap -. Then only coordinate i is decreased by 1.

Since the columns are found from the end, they are stored in reverse order. The function returns the number of columns, so that main function knows how many characters to print in each row.

## Proof of Optimality 
**Subproblem**: D = the maximum number of matched columns for the prefixes of lengths i0 to i_(k-1).

**Relation**: When all of the last letters of the prefixes are matched in one column, giving diagonal + 1. When the last letter of some sequence is not matched, giving neighbor of that sequence. It tries every option and takes the maximum. 

**Topological order**: increasing array index.

**Base**: D=0 when some i_t = 0. 

**Original**: D[total-1]

**Time**: (n+1)k subproblems ⨉ O(k) = O(k∙(n+1)k)

Since the relation tries every possible option for the last letters and takes the best one, and every subproblem is computed before it is used, the recurrence gives the optimal value.


## Theoretical Analysis
### Time complexity
The table has at most (n+1)k cells. For each cell, it checks k coordinates, compares k letters, and looks at k neighbors, which takes O(k) time. Therefore, the total time is O(k∙(n+1)k). The traceback takes at most k∙n steps.

### Space complexity
The table uses one byte per cell, so it needs (n+1)k bytes. The other arrays use only O(k∙n) space, so the space complexity is O((n+1)k).

### Cost analysis
When k increases by 1, the number of cells is multiplied by about n+1 and the work per cell also grows slightly, so the cost grows exponentially in k. For the largest test size, the table has 76^5 = 2,535,525,376 cells (k = 5, n = 75). It is about 2.5 GB with one byte per cell, which is within the 14GB limit.
