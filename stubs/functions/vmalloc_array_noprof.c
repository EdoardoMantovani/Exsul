void *vmalloc_array_noprof(size_t n, size_t size){
	return calloc(n, size);
}
