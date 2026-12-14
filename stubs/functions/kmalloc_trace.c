void *kmalloc_trace(void *s, int gfpflags, int size){
	void *ret = NULL;

	if(size <= 0){
		return NULL;
	}
	/* avoid 's' in this function */
	ret = calloc(1, size);
	return ret;
}
