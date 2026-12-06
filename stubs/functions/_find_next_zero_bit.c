unsigned long _find_next_zero_bit(const unsigned long *addr, unsigned long nbits, unsigned long start){
	return FIND_NEXT_BIT(~addr[idx], /* nop */, nbits, start);
}
