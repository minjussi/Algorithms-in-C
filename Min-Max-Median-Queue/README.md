# Min-Max-Median Priority Queue

## Overall Structure

 The goal is to support insertion and deletion in O(log n) time and queries in O(1) time. A binary heap keeps only the smallest or largest element at the top, so a single heap cannot give the median. To solve this, the elements are split into two halves: LOW holds the smaller half and HIGH holds the larger half, with LOW having the same number of elements as HIGH or one more. The lower median is then the maximum of LOW. Also, both the largest and smallest element of each half are needed, each half keeps its elements in two heaps, a max-heap and min-heap. Therefore, there are 4 heaps (LOW.byMin, LOW.byMax, HIGH.byMin, HIGH.byMax), and the minimum, the median, and the maximum are always at the top of one of them. 
 
 Every node contains its value, side, and position. The side variable represents if the node is in low or high position. Since each element is stored in both heaps of that half, an element removed from one heap must also be removed from the other. So, pos[0] and pos[1] record the node’s index in the min-heap and the max-heap of its half. With these positions, a node can be removed from the heap directly in O(log n) time without any search. Each heap stores an array of nodes representing the top at a[0] (a), the number of elements (size), whether it is a max-heap or min-heap (isMax), and the entry of Node.pos[] to update when a node moves (posIdx). 

## Theoretical analysis

