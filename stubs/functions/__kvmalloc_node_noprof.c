void *__kvmalloc_node_noprof(size_t size, int flags, int node){
	void*p = NULL;

	p = calloc(1, size);
	return p;
}
