bool __bitmap_subset(unsigned long *bitmap1, unsigned long *bitmap2, unsigned int bits){
	unsigned int k = 0;
	unsigned int lim = 0;

	lim = bits/BITS_PER_LONG;
	for (k = 0; k < lim; ++k){
		if (bitmap1[k] & ~bitmap2[k]){
			return false;
		}
	}

	if (bits % BITS_PER_LONG){
		if ((bitmap1[k] & ~bitmap2[k]) & BITMAP_LAST_WORD_MASK(bits)){
			return false;
		}
	}

	return true;
}
