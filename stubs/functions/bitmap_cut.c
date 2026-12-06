void bitmap_cut(unsigned long *dst, unsigned long *src, unsigned int first, unsigned int cut, unsigned int nbits){
	unsigned int len = BITS_TO_LONGS(nbits);
	unsigned long keep = 0, carry;

	if (first % BITS_PER_LONG) {
		keep = src[first / BITS_PER_LONG] & (~0UL >> (BITS_PER_LONG - first % BITS_PER_LONG));
	}

	memmove(dst, src, len * sizeof(*dst));

	while (cut--) {
		for (unsigned int i = first / BITS_PER_LONG; i < len; i++) {
			if (i < len - 1){
				carry = dst[i + 1] & 1UL;
			}else{
				carry = 0;
			}
			dst[i] = (dst[i] >> 1) | (carry << (BITS_PER_LONG - 1));
		}
	}

	dst[first / BITS_PER_LONG] &= ~0UL << (first % BITS_PER_LONG);
	dst[first / BITS_PER_LONG] |= keep;
}
