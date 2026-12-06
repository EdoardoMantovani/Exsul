void *__vcalloc_noprof(size_t n, size_t size, int flags){
	return calloc(n, size);
}
