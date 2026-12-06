struct ieee80211_hw *ieee80211_alloc_hw_nm(size_t priv_data_len, struct ieee80211_ops *ieee80211_ops, const char *requested_name){
	bool emulate_chanctx = false;
	size_t hw_size = 0;
	size_t hw_alloc_size = 0;
	struct wiphy *wiphy = NULL;
	struct ieee80211_hw *hw = NULL;
	struct ieee80211_local *local = NULL;

	if(priv_data_len == 0 || ieee80211_ops == NULL){
		return NULL;
	}

	if (director.runtime_generated_structs == NULL) {
		return NULL;
	}

	/* The driver was compiled against the kernel's ieee80211_hw layout. Keep
	 * that ABI-sized object separate from our userspace-only local state. */
	hw_size = director.struct_sizes.ieee80211_hw;
	if (hw_size == 0 || hw_size > SIZE_MAX - 31){
		return NULL;
	}
	hw_alloc_size = ALIGN(hw_size, 32);
	if (priv_data_len > SIZE_MAX - hw_alloc_size){
		return NULL;
	}
	hw_alloc_size += priv_data_len;
	wiphy = wiphy_new_nm(NULL, /*&mac80211_config_ops,*/ 0, requested_name);

	if (wiphy == NULL){
		return NULL;
	}

	wiphy->flags |= WIPHY_FLAG_NETNS_OK |
			WIPHY_FLAG_4ADDR_AP |
			WIPHY_FLAG_4ADDR_STATION |
			WIPHY_FLAG_REPORTS_OBSS |
			WIPHY_FLAG_OFFCHAN_TX;

	if (emulate_chanctx || ieee80211_ops->remain_on_channel){
		wiphy->flags |= WIPHY_FLAG_HAS_REMAIN_ON_CHANNEL;
	}
	wiphy->bss_param_support = WIPHY_BSS_PARAM_CTS_PROT |
				   WIPHY_BSS_PARAM_SHORT_PREAMBLE |
				   WIPHY_BSS_PARAM_SHORT_SLOT_TIME |
				   WIPHY_BSS_PARAM_BASIC_RATES |
				   WIPHY_BSS_PARAM_AP_ISOLATE |
				   WIPHY_BSS_PARAM_HT_OPMODE |
				   WIPHY_BSS_PARAM_P2P_CTWINDOW |
				   WIPHY_BSS_PARAM_P2P_OPPPS;
	wiphy->features |= NL80211_FEATURE_SK_TX_STATUS |
			   NL80211_FEATURE_SAE |
			   NL80211_FEATURE_HT_IBSS |
			   NL80211_FEATURE_VIF_TXPOWER |
			   NL80211_FEATURE_MAC_ON_CREATE |
			   NL80211_FEATURE_USERSPACE_MPM |
			   NL80211_FEATURE_FULL_AP_CLIENT_STATE;
	wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_FILS_STA);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_CONTROL_PORT_OVER_NL80211);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_CONTROL_PORT_NO_PREAUTH);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_CONTROL_PORT_OVER_NL80211_TX_STATUS);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_SCAN_FREQ_KHZ);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_POWERED_ADDR_CHANGE);

	if (ieee80211_ops->hw_scan == NULL) {
		wiphy->features |= NL80211_FEATURE_LOW_PRIORITY_SCAN |
				   NL80211_FEATURE_AP_SCAN;
		/*
		 * if the driver behaves correctly using the probe request
		 * (template) from mac80211, then both of these should be
		 * supported even with hw scan - but let drivers opt in.
		 */
		wiphy_ext_feature_set(wiphy,
				      NL80211_EXT_FEATURE_SCAN_RANDOM_SN);
		wiphy_ext_feature_set(wiphy,
				      NL80211_EXT_FEATURE_SCAN_MIN_PREQ_CONTENT);
	}

	if (!ieee80211_ops->set_key) {
		wiphy->flags |= WIPHY_FLAG_IBSS_RSN;
		#ifndef NL80211_EXT_FEATURE_SPP_AMSDU_SUPPORT
		#define NL80211_EXT_FEATURE_SPP_AMSDU_SUPPORT 70
		#endif
		wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_SPP_AMSDU_SUPPORT);
	}

	wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_TXQS);
	wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_RRM);

	wiphy->bss_priv_size = sizeof(struct ieee80211_bss);

	director.ieee80211_local = (struct ieee80211_local *)calloc(1, sizeof(struct ieee80211_local));
	if(director.ieee80211_local == NULL){
		goto err_free;
	}
	local = director.ieee80211_local;
	local->wiphy = wiphy;
	hw = calloc(1, hw_alloc_size);
	if(hw == NULL){
		goto err_free;
	}
	local->ieee80211_hw = hw;

	if (sta_info_init(local)){
		goto err_free;
	}

	hw->wiphy = wiphy;
	hw->priv = (char *)hw + ALIGN(hw_size, 32); /* 'NETDEV_ALIGN' = 32 */

	local->ieee80211_ops = ieee80211_ops;
	local->emulate_chanctx = emulate_chanctx;

	/*
	 * We need a bit of data queued to build aggregates properly, so
	 * instruct the TCP stack to allow more than a single ms of data
	 * to be queued in the stack. The value is a bit-shift of 1
	 * second, so 7 is ~8ms of queued data. Only affects local TCP
	 * sockets.
	 * This is the default, anyhow - drivers may need to override it
	 * for local reasons (longer buffers, longer completion time, or
	 * similar).
	 */
	hw->tx_sk_pacing_shift = 7;
	/* set up some defaults */
	hw->queues = 1;
	hw->max_rates = 1;
	hw->max_report_rates = 0;
	hw->max_rx_aggregation_subframes = IEEE80211_MAX_AMPDU_BUF_HT;
	hw->max_tx_aggregation_subframes = IEEE80211_MAX_AMPDU_BUF_HT;
	hw->offchannel_tx_hw_queue = IEEE80211_INVAL_HW_QUEUE;
	hw->conf.long_frame_max_tx_count = wiphy->retry_long;
	hw->conf.short_frame_max_tx_count = wiphy->retry_short;
	hw->radiotap_mcs_details = IEEE80211_RADIOTAP_MCS_HAVE_MCS |
					 IEEE80211_RADIOTAP_MCS_HAVE_GI |
					 IEEE80211_RADIOTAP_MCS_HAVE_BW;
	hw->radiotap_vht_details = IEEE80211_RADIOTAP_VHT_KNOWN_GI |
					 IEEE80211_RADIOTAP_VHT_KNOWN_BANDWIDTH;
	hw->uapsd_queues = IEEE80211_DEFAULT_UAPSD_QUEUES;
	hw->uapsd_max_sp_len = IEEE80211_DEFAULT_MAX_SP_LEN;
	hw->max_mtu = IEEE80211_MAX_DATA_LEN;
	local->ext_capa[7] = WLAN_EXT_CAPA8_OPMODE_NOTIF;

	INIT_LIST_HEAD(&local->interfaces);
	INIT_LIST_HEAD(&local->mon_list);
	INIT_LIST_HEAD(&local->reg_requests_list);
	INIT_LIST_HEAD(&local->wiphy_work_list);

	pthread_mutex_init(&local->iflist_mtx, NULL);
	pthread_mutex_init(&local->wiphy_work_queue_mutex, NULL);
	local->airtime_flags = AIRTIME_USE_TX | AIRTIME_USE_RX;
	local->aql_threshold = IEEE80211_AQL_THRESHOLD;
	atomic_store(&local->aql_total_pending_airtime, 0);
	INIT_LIST_HEAD(&local->chanctx_list);

	for (int i = 0; i < IEEE80211_MAX_QUEUES; i++) {
		skb_queue_head_init(&local->pending[i]);
		atomic_store(&local->agg_queue_stop[i], 0);
	}

	skb_queue_head_init(&local->skb_queue);
	skb_queue_head_init(&local->skb_queue_unreliable);

	/* if everything went fine, attach 'ieee80211_ops' to the main controller! */
	director.ieee80211_ops = ieee80211_ops;

	return hw;

	err_free:
	if(director.ieee80211_local != NULL){
		free(director.ieee80211_local->ieee80211_hw);
		free(director.ieee80211_local);
		director.ieee80211_local = NULL;
	}
	wiphy_free(wiphy);
	return NULL;
}
