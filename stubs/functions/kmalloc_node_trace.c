void *kmalloc_node_trace(void *s, int gfpflags, int node, size_t size){
	void*ret = NULL;

	if(size <= 0){
		return NULL;
	}
	ret = calloc(1, size);
	return ret;
}
