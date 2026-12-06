char *kstrndup(const char *s, size_t max, int gfp){
	int size = 0;
	unsigned char *buf = NULL;

	size = strnlen(s, max);
	buf = calloc(1, size + 1);
	if(buf == NULL){
		return NULL;
	}
	memcpy(buf, s, size);
	buf[size] = '\0';
	return buf;
}
