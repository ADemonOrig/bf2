#ifndef _bf2_error_h
#define _bf2_error_h

typedef int bf2_error_t;

#define bf2_error_no 0
#define bf2_error_allocate_memory 1
#define bf2_error_open_file 2
#define bf2_error_read_file 3

#define bf2_ok bf2_error_no

#endif
