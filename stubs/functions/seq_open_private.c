int seq_open_private(struct file *filp, const struct seq_operations *ops, int psize){
	int ret = 0;

	ret = __seq_open_private(filp, ops, psize) ? 0 : -ENOMEM;
	return ret;
}
