void *__seq_open_private(struct file *f, const struct seq_operations *ops, int psize){
	int ret = 0;
	void *private = NULL;
	struct seq_file *seq = NULL;

	private = calloc(1, psize);
	if (private == NULL){
		goto out;
	}
	ret = seq_open(f, ops);
	if (ret < 0){
		goto out_free;
	}
	seq = f->private_data;
	seq->private = private;
	return private;

	out_free:
	kfree(private);
	out:
	return NULL;
}

