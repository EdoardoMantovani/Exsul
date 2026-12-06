void *kvmemdup(const void *src, size_t len, int gfp){
	void *p = NULL;

	p = calloc(1, len);
	if (p != NULL){
		memcpy(p, src, len);
	}
	return p;
}
