int skb_to_sgvec(struct sk_buff *skb, struct scatterlist *sg, int offset, int len){
	int ret = 0;
	int nsg = 0;

	nsg = __skb_to_sgvec(skb, sg, offset, len, 0);
	if (nsg <= 0){
		ret = nsg;
		return ret;
	}
	/* sg_mark_end(&sg[nsg - 1]); */
	ret = nsg;
	return ret;
}
