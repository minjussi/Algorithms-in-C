# Min-Max-Median Priority Queue

## Overall Structure

 The goal is to support insertion and deletion in O(log n) time and queries in O(1) time. A binary heap keeps only the smallest or largest element at the top, so a single heap cannot give the median. To solve this, the elements are split into two halves: LOW holds the smaller half and HIGH holds the larger half, with LOW having the same number of elements as HIGH or one more. The lower median is then the maximum of LOW. Also, both the largest and smallest element of each half are needed, each half keeps its elements in two heaps, a max-heap and min-heap. Therefore, there are 4 heaps (LOW.byMin, LOW.byMax, HIGH.byMin, HIGH.byMax), and the minimum, the median, and the maximum are always at the top of one of them. 
 
 Every node contains its value, side, and position. The side variable represents if the node is in low or high position. Since each element is stored in both heaps of that half, an element removed from one heap must also be removed from the other. So, pos[0] and pos[1] record the node’s index in the min-heap and the max-heap of its half. With these positions, a node can be removed from the heap directly in O(log n) time without any search. Each heap stores an array of nodes representing the top at a[0] (a), the number of elements (size), whether it is a max-heap or min-heap (isMax), and the entry of Node.pos[] to update when a node moves (posIdx). 

## Performance Analysis
### Time Complexity
A heap of size m has height log m, so each heap function (heapify_up, heapify_down, heap_push, and heap_remove) takes O(log n) time. insert and delete function works on the two heaps of one half, and rebalance moves at most one node. Therefore, each of them takes O(log n) time and find function takes O(1) because it only reads a heap top.

No lazy deletion is used. A removed node is deleted from both heaps immediately, so there is no garbage in the heaps. As a result, the worst case and amortized bounds are the same, and processing N commands takes O(N log N) time in total.

### Space Complexity
The program allocates one node array of size N and four heap arrays of size N, where N is the first line of the input file that represents the number of operations. Therefore, the total space is O(N). 

### Comparison with simple array-based approach
 There are two kinds of simple array-based approach; unsorted array and sorted array. An unsorted array makes insertion O(1), but every find and delete O(n). On the other hand, a sorted array finds element O(1). However, insertion and deletion must shift elements to keep sorted state, so both take O(n). 

In contrast, this design takes O(log n) time for insertion and deletion and O(1) time for every find. Over N commands, both array-based approaches takes O(N2) time in the worst case, while this design takes O(N log N). 

