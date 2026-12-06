struct sk_buff *ieee80211_probereq_get(struct ieee80211_hw *hw, u8 *src_addr, u8 *ssid, size_t ssid_len, size_t tailroom){
	int ie_ssid_len = 0;
	u8 *pos = NULL;
	struct sk_buff *skb = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_hdr_3addr *hdr = NULL;

	local = director.ieee80211_local;
	ie_ssid_len = 2 + ssid_len;
	skb = dev_alloc_skb(hw->extra_tx_headroom + sizeof(*hdr) + ie_ssid_len + tailroom);
	if (skb == NULL){
		return NULL;
	}

	skb_reserve(skb, hw->extra_tx_headroom);

	hdr = skb_put_zero(skb, sizeof(*hdr));
	hdr->frame_control = cpu_to_le16(IEEE80211_FTYPE_MGMT | IEEE80211_STYPE_PROBE_REQ);
	eth_broadcast_addr(hdr->addr1);
	memcpy(hdr->addr2, src_addr, ETH_ALEN);
	eth_broadcast_addr(hdr->addr3);

	pos = skb_put(skb, ie_ssid_len);
	*pos++ = WLAN_EID_SSID;
	*pos++ = ssid_len;
	if (ssid_len){
		memcpy(pos, ssid, ssid_len);
	}
	pos += ssid_len;
	return skb;
}
