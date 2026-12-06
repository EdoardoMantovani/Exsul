int timer_shutdown(struct timer_list *timer){
	int ret = 0;

	/* the issue with this function is that in time.h there is a different function with the same exact name ('timer_shutdown'),
	 * as a fix, I will include the relocation handling for this function directly in 'src/main.c'
	 */
	ret = __timer_delete(timer, true);
	return ret;
}
