#ifndef __INCLUDE_SORTING_COUNTING_SORT_H__
#define __INCLUDE_SORTING_COUNTING_SORT_H__

#include <stddef.h>

/**
 * Sort NMEMB elements of BASE, of SIZE bytes each,
 * using KEY to extract a sorting key from each element.
 */
void 
counting_sort
(
    void * base, 
    size_t nmemb, 
    size_t size, 
    size_t (*key)(const void *)
);

#endif // __INCLUDE_SORTING_COUNTING_SORT_H__
