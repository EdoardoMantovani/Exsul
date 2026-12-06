int _timer_delete(struct timer_list *timer){
	int ret = 0;

	ret = __timer_delete(timer, false);
	return ret;
}
