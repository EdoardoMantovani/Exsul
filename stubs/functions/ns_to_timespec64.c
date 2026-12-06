struct timespec64 ns_to_timespec64(const s64 nsec){
	struct timespec64 ts = {};

	ts.tv_sec = nsec / NSEC_PER_SEC;
	ts.tv_nsec = nsec % NSEC_PER_SEC;
	if(ts.tv_nsec < 0){
		ts.tv_sec--;
		ts.tv_nsec += NSEC_PER_SEC;
	}
	return ts;
}
