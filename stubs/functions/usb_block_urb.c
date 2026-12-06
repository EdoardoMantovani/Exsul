void usb_block_urb(struct urb *urb){
	if (urb == NULL){
		return;
	}
	#ifdef __clang__
	__c11_atomic_fetch_add(&urb->reject, 1, memory_order_release);
	#else
	atomic_fetch_add_explicit(&urb->reject, 1, memory_order_release);
	#endif
}
