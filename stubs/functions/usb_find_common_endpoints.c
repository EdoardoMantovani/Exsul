int usb_find_common_endpoints(struct usb_host_interface *alt, struct usb_endpoint_descriptor **bulk_in,	struct usb_endpoint_descriptor **bulk_out, struct usb_endpoint_descriptor **int_in, struct usb_endpoint_descriptor **int_out){
	int ret = 0;
	struct usb_endpoint_descriptor *epd = NULL;

	if (bulk_in){
		*bulk_in = NULL;
	}
	if (bulk_out){
		*bulk_out = NULL;
	}
	if (int_in){
		*int_in = NULL;
	}
	if (int_out){
		*int_out = NULL;
	}
	for (int i = 0; i < alt->desc.bNumEndpoints; ++i) {
		epd = &alt->endpoint[i].desc;

		if (match_endpoint(epd, bulk_in, bulk_out, int_in, int_out)){
			return ret;
		}
	}
	ret = -EINVAL;
	#ifdef ENABLE_DBG_PRINT
	printf("[!] failed to find usb endpoints!\n");
	#endif
	return ret;
}
