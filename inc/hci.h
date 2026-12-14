/* base header used for the hci related operations */

#define bt_cb(skb)			((struct bt_skb_cb *)((skb)->cb))

#define hci_skb_pkt_type(skb)		bt_cb((skb))->pkt_type
#define hci_skb_pkt_status(skb)		bt_cb((skb))->pkt_status
#define hci_skb_pkt_seqnum(skb)		bt_cb((skb))->pkt_seqnum
#define hci_skb_expect(skb)		bt_cb((skb))->expect
#define hci_skb_opcode(skb)		bt_cb((skb))->hci.opcode
#define hci_skb_event(skb)		bt_cb((skb))->hci.req_event
#define hci_skb_sk(skb)			bt_cb((skb))->hci.sk

#ifndef INIT_WORK
#define INIT_WORK(work, function)	hci_init_work((void *)(work), (function))
#endif

#ifndef INIT_DELAYED_WORK
#define INIT_DELAYED_WORK(w, function)	hci_init_delayed_work((void *)(w), (function))
#endif

/* Command opcode pack/unpack */
#define hci_opcode_pack(ogf, ocf)	((__u16) ((ocf & 0x03ff)|(ogf << 10)))
#define hci_opcode_ogf(op)		(op >> 10)
#define hci_opcode_ocf(op)		(op & 0x03ff)

/* ACL handle and flags pack/unpack */
#define hci_handle_pack(h, f)		((__u16) ((h & 0x0fff)|(f << 12)))
#define hci_handle(h)			(h & 0x0fff)
#define hci_flags(h)			(h >> 12)

/* ISO handle and flags pack/unpack */
#define hci_iso_flags_pb(f)		(f & 0x0003)
#define hci_iso_flags_ts(f)		((f >> 2) & 0x0001)
#define hci_iso_flags_pack(pb, ts)	((pb & 0x03) | ((ts & 0x01) << 2))

/* ISO data length and flags pack/unpack */
#define hci_iso_data_len_pack(h, f)	((__u16) ((h) | ((f) << 14)))
#define hci_iso_data_len(h)		((h) & 0x3fff)
#define hci_iso_data_flags(h)		((h) >> 14)

#define hci_dev_set_flag(hci_dev, nr)             set_bit((nr), (hci_dev)->dev_flags)
#define hci_dev_clear_flag(hci_dev, nr)           clear_bit((nr), (hci_dev)->dev_flags)
#define hci_dev_change_flag(hci_dev, nr)          change_bit((nr), (hci_dev)->dev_flags)
#define hci_dev_test_flag(hci_dev, nr)            test_bit((nr), (hci_dev)->dev_flags)
#define hci_dev_test_and_set_flag(hci_dev, nr)    test_and_set_bit((nr), (hci_dev)->dev_flags)
#define hci_dev_test_and_clear_flag(hci_dev, nr)  test_and_clear_bit((nr), (hci_dev)->dev_flags)
#define hci_dev_test_and_change_flag(hci_dev, nr) test_and_change_bit((nr), (hci_dev)->dev_flags)

#define hci_set_quirk(hci_dev, nr)		set_bit((nr), (hci_dev)->quirk_flags)
#define hci_clear_quirk(hci_dev, nr)		clear_bit((nr), (hci_dev)->quirk_flags)
#define hci_test_quirk(hci_dev, nr)		test_bit((nr), (hci_dev)->quirk_flags)

#define HCI_RAW_QUEUE_MAX 256

/* HCI timeouts */
#define HCI_DISCONN_TIMEOUT		msecs_to_jiffies(2000)	/* 2 seconds */
#define HCI_PAIRING_TIMEOUT		msecs_to_jiffies(60000)	/* 60 seconds */
#define HCI_INIT_TIMEOUT		msecs_to_jiffies(10000)	/* 10 seconds */
#define HCI_CMD_TIMEOUT			msecs_to_jiffies(2000)	/* 2 seconds */
#define HCI_NCMD_TIMEOUT		msecs_to_jiffies(4000)	/* 4 seconds */
#define HCI_ACL_TX_TIMEOUT		msecs_to_jiffies(45000)	/* 45 seconds */
#define HCI_AUTO_OFF_TIMEOUT		msecs_to_jiffies(2000)	/* 2 seconds */
#define HCI_ACL_CONN_TIMEOUT		msecs_to_jiffies(20000)	/* 20 seconds */
#define HCI_LE_CONN_TIMEOUT		msecs_to_jiffies(20000)	/* 20 seconds */
#define DEVCOREDUMP_TIMEOUT		msecs_to_jiffies(10000)	/* 10 seconds */
#define HCI_ISO_TX_TIMEOUT		usecs_to_jiffies(0x7fffff) /* 8388607 usecs */

/* HCI data types */
#define HCI_COMMAND_PKT			0x01
#define HCI_ACLDATA_PKT			0x02
#define HCI_SCODATA_PKT			0x03
#define HCI_EVENT_PKT			0x04
#define HCI_ISODATA_PKT			0x05
#define HCI_DIAG_PKT			0xf0
#define HCI_DRV_PKT			0xf1
#define HCI_VENDOR_PKT			0xff

/* Driver specific OGF (Opcode Group Field)
 * Commands in this group may have different meanings across different drivers.
 */
#define HCI_DRV_OGF_DRIVER_SPECIFIC	0x01

#define HCI_REQ_START			BIT(0)
#define HCI_REQ_SKB			BIT(1)

/* HCI packet types */
#define HCI_DM1				0x0008
#define HCI_DM3				0x0400
#define HCI_DM5				0x4000
#define HCI_DH1				0x0010
#define HCI_DH3				0x0800
#define HCI_DH5				0x8000

#define HCI_HV1				0x0020
#define HCI_HV2				0x0040
#define HCI_HV3				0x0080

/* eSCO packet types */
#define ESCO_HV1			0x0001
#define ESCO_HV2			0x0002
#define ESCO_HV3			0x0004
#define ESCO_EV3			0x0008
#define ESCO_EV4			0x0010
#define ESCO_EV5			0x0020
#define ESCO_2EV3			0x0040
#define ESCO_3EV3			0x0080
#define ESCO_2EV5			0x0100
#define ESCO_3EV5			0x0200

/* ACL flags */
#define ACL_START_NO_FLUSH	0x00
#define ACL_CONT		0x01
#define ACL_START		0x02
#define ACL_COMPLETE		0x03
#define ACL_ACTIVE_BCAST	0x04
#define ACL_PICO_BCAST		0x08

/* ISO PB flags */
#define ISO_START		0x00
#define ISO_CONT		0x01
#define ISO_SINGLE		0x02
#define ISO_END			0x03

/* ISO TS flags */
#define ISO_TS			0x01

/* Baseband links */
#define SCO_LINK	0x00
#define ACL_LINK	0x01
#define ESCO_LINK	0x02
/* Low Energy links do not have defined link type. Use invented one */
#define LE_LINK		0x80
#define CIS_LINK	0x82
#define BIS_LINK	0x83
#define PA_LINK		0x84
#define INVALID_LINK	0xff

/* LMP features */
#define LMP_3SLOT	0x01
#define LMP_5SLOT	0x02
#define LMP_ENCRYPT	0x04
#define LMP_SOFFSET	0x08
#define LMP_TACCURACY	0x10
#define LMP_RSWITCH	0x20
#define LMP_HOLD	0x40
#define LMP_SNIFF	0x80

#define LMP_PARK	0x01
#define LMP_RSSI	0x02
#define LMP_QUALITY	0x04
#define LMP_SCO		0x08
#define LMP_HV2		0x10
#define LMP_HV3		0x20
#define LMP_ULAW	0x40
#define LMP_ALAW	0x80

#define LMP_CVSD	0x01
#define LMP_PSCHEME	0x02
#define LMP_PCONTROL	0x04
#define LMP_TRANSPARENT	0x08

#define LMP_EDR_2M		0x02
#define LMP_EDR_3M		0x04
#define LMP_RSSI_INQ	0x40
#define LMP_ESCO	0x80

#define LMP_EV4		0x01
#define LMP_EV5		0x02
#define LMP_NO_BREDR	0x20
#define LMP_LE		0x40
#define LMP_EDR_3SLOT	0x80

#define LMP_EDR_5SLOT	0x01
#define LMP_SNIFF_SUBR	0x02
#define LMP_PAUSE_ENC	0x04
#define LMP_EDR_ESCO_2M	0x20
#define LMP_EDR_ESCO_3M	0x40
#define LMP_EDR_3S_ESCO	0x80

#define LMP_EXT_INQ	0x01
#define LMP_SIMUL_LE_BR	0x02
#define LMP_SIMPLE_PAIR	0x08
#define LMP_ERR_DATA_REPORTING 0x20
#define LMP_NO_FLUSH	0x40

#define LMP_LSTO	0x01
#define LMP_INQ_TX_PWR	0x02
#define LMP_EXTFEATURES	0x80

/* Extended LMP features */
#define LMP_CPB_CENTRAL		0x01
#define LMP_CPB_PERIPHERAL	0x02
#define LMP_SYNC_TRAIN		0x04
#define LMP_SYNC_SCAN		0x08

#define LMP_SC		0x01
#define LMP_PING	0x02

/* Host features */
#define LMP_HOST_SSP		0x01
#define LMP_HOST_LE		0x02
#define LMP_HOST_LE_BREDR	0x04
#define LMP_HOST_SC		0x08

/* LE features */
#define HCI_LE_ENCRYPTION		0x01
#define HCI_LE_CONN_PARAM_REQ_PROC	0x02
#define HCI_LE_PERIPHERAL_FEATURES	0x08
#define HCI_LE_PING			0x10
#define HCI_LE_DATA_LEN_EXT		0x20
#define HCI_LE_LL_PRIVACY		0x40
#define HCI_LE_EXT_SCAN_POLICY		0x80
#define HCI_LE_PHY_2M			0x01
#define HCI_LE_PHY_CODED		0x08
#define HCI_LE_EXT_ADV			0x10
#define HCI_LE_PERIODIC_ADV		0x20
#define HCI_LE_CHAN_SEL_ALG2		0x40
#define HCI_LE_PAST_SENDER		0x01
#define HCI_LE_PAST_RECEIVER		0x02
#define HCI_LE_CIS_CENTRAL		0x10
#define HCI_LE_CIS_PERIPHERAL		0x20
#define HCI_LE_ISO_BROADCASTER		0x40
#define HCI_LE_ISO_SYNC_RECEIVER	0x80
#define HCI_LE_LL_EXT_FEATURE		0x80
#define HCI_LE_CS			0x40
#define HCI_LE_CS_HOST			0x80
#define HCI_LE_SCI			0x01	/* byte 9 - Shorter Connection Intervals */
#define HCI_LE_SCI_HOST			0x02	/* byte 9 - Shorter Connection Intervals (Host) */

/* Connection modes */
#define HCI_CM_ACTIVE	0x0000
#define HCI_CM_HOLD	0x0001
#define HCI_CM_SNIFF	0x0002
#define HCI_CM_PARK	0x0003

/* Link policies */
#define HCI_LP_RSWITCH	0x0001
#define HCI_LP_HOLD	0x0002
#define HCI_LP_SNIFF	0x0004
#define HCI_LP_PARK	0x0008

/* Link modes */
#define HCI_LM_ACCEPT	0x8000
#define HCI_LM_MASTER	0x0001
#define HCI_LM_AUTH	0x0002
#define HCI_LM_ENCRYPT	0x0004
#define HCI_LM_TRUSTED	0x0008
#define HCI_LM_RELIABLE	0x0010
#define HCI_LM_SECURE	0x0020
#define HCI_LM_FIPS	0x0040

/* Authentication types */
#define HCI_AT_NO_BONDING		0x00
#define HCI_AT_NO_BONDING_MITM		0x01
#define HCI_AT_DEDICATED_BONDING	0x02
#define HCI_AT_DEDICATED_BONDING_MITM	0x03
#define HCI_AT_GENERAL_BONDING		0x04
#define HCI_AT_GENERAL_BONDING_MITM	0x05

/* I/O capabilities */
#define HCI_IO_DISPLAY_ONLY	0x00
#define HCI_IO_DISPLAY_YESNO	0x01
#define HCI_IO_KEYBOARD_ONLY	0x02
#define HCI_IO_NO_INPUT_OUTPUT	0x03

/* Link Key types */
#define HCI_LK_COMBINATION		0x00
#define HCI_LK_LOCAL_UNIT		0x01
#define HCI_LK_REMOTE_UNIT		0x02
#define HCI_LK_DEBUG_COMBINATION	0x03
#define HCI_LK_UNAUTH_COMBINATION_P192	0x04
#define HCI_LK_AUTH_COMBINATION_P192	0x05
#define HCI_LK_CHANGED_COMBINATION	0x06
#define HCI_LK_UNAUTH_COMBINATION_P256	0x07
#define HCI_LK_AUTH_COMBINATION_P256	0x08

/* ---- HCI Error Codes ---- */
#define HCI_ERROR_UNKNOWN_CONN_ID	0x02
#define HCI_ERROR_AUTH_FAILURE		0x05
#define HCI_ERROR_PIN_OR_KEY_MISSING	0x06
#define HCI_ERROR_MEMORY_EXCEEDED	0x07
#define HCI_ERROR_CONNECTION_TIMEOUT	0x08
#define HCI_ERROR_COMMAND_DISALLOWED	0x0c
#define HCI_ERROR_REJ_LIMITED_RESOURCES	0x0d
#define HCI_ERROR_REJ_BAD_ADDR		0x0f
#define HCI_ERROR_INVALID_PARAMETERS	0x12
#define HCI_ERROR_REMOTE_USER_TERM	0x13
#define HCI_ERROR_REMOTE_LOW_RESOURCES	0x14
#define HCI_ERROR_REMOTE_POWER_OFF	0x15
#define HCI_ERROR_LOCAL_HOST_TERM	0x16
#define HCI_ERROR_PAIRING_NOT_ALLOWED	0x18
#define HCI_ERROR_UNSUPPORTED_REMOTE_FEATURE	0x1a
#define HCI_ERROR_INVALID_LL_PARAMS	0x1e
#define HCI_ERROR_UNSPECIFIED		0x1f
#define HCI_ERROR_ADVERTISING_TIMEOUT	0x3c
#define HCI_ERROR_CANCELLED_BY_HOST	0x44

/* Flow control modes */
#define HCI_FLOW_CTL_MODE_PACKET_BASED	0x00
#define HCI_FLOW_CTL_MODE_BLOCK_BASED	0x01

/* The core spec defines 127 as the "not available" value */
#define HCI_TX_POWER_INVALID	127
#define HCI_RSSI_INVALID	127

#define HCI_SYNC_HANDLE_INVALID	0xffff
#define HCI_SID_INVALID		0xff

#define HCI_ROLE_MASTER		0x00
#define HCI_ROLE_SLAVE		0x01

/* Extended Inquiry Response field types */
#define EIR_FLAGS		0x01 /* flags */
#define EIR_UUID16_SOME		0x02 /* 16-bit UUID, more available */
#define EIR_UUID16_ALL		0x03 /* 16-bit UUID, all listed */
#define EIR_UUID32_SOME		0x04 /* 32-bit UUID, more available */
#define EIR_UUID32_ALL		0x05 /* 32-bit UUID, all listed */
#define EIR_UUID128_SOME	0x06 /* 128-bit UUID, more available */
#define EIR_UUID128_ALL		0x07 /* 128-bit UUID, all listed */
#define EIR_NAME_SHORT		0x08 /* shortened local name */
#define EIR_NAME_COMPLETE	0x09 /* complete local name */
#define EIR_TX_POWER		0x0A /* transmit power level */
#define EIR_CLASS_OF_DEV	0x0D /* Class of Device */
#define EIR_SSP_HASH_C192	0x0E /* Simple Pairing Hash C-192 */
#define EIR_SSP_RAND_R192	0x0F /* Simple Pairing Randomizer R-192 */
#define EIR_DEVICE_ID		0x10 /* device ID */
#define EIR_APPEARANCE		0x19 /* Device appearance */
#define EIR_SERVICE_DATA	0x16 /* Service Data */
#define EIR_LE_BDADDR		0x1B /* LE Bluetooth device address */
#define EIR_LE_ROLE		0x1C /* LE role */
#define EIR_SSP_HASH_C256	0x1D /* Simple Pairing Hash C-256 */
#define EIR_SSP_RAND_R256	0x1E /* Simple Pairing Rand R-256 */
#define EIR_LE_SC_CONFIRM	0x22 /* LE SC Confirmation Value */
#define EIR_LE_SC_RANDOM	0x23 /* LE SC Random Value */

/* Low Energy Advertising Flags */
#define LE_AD_LIMITED		0x01 /* Limited Discoverable */
#define LE_AD_GENERAL		0x02 /* General Discoverable */
#define LE_AD_NO_BREDR		0x04 /* BR/EDR not supported */
#define LE_AD_SIM_LE_BREDR_CTRL	0x08 /* Simultaneous LE & BR/EDR Controller */
#define LE_AD_SIM_LE_BREDR_HOST	0x10 /* Simultaneous LE & BR/EDR Host */

/* Bluetooth versions */
#define BLUETOOTH_VER_1_1		1
#define BLUETOOTH_VER_1_2		2
#define BLUETOOTH_VER_2_0		3
#define BLUETOOTH_VER_2_1		4
#define BLUETOOTH_VER_4_0		6

/* ---- HCI Packet structures ---- */
#define HCI_COMMAND_HDR_SIZE	 	3
#define HCI_EVENT_HDR_SIZE  		2
#define HCI_ACL_HDR_SIZE     		4
#define HCI_SCO_HDR_SIZE     		3
#define HCI_ISO_HDR_SIZE     		4

/* Reserv for core and drivers use */
#define BT_SKB_RESERVE			8

#define BTPROTO_L2CAP			0
#define BTPROTO_HCI			1
#define BTPROTO_SCO			2
#define BTPROTO_RFCOMM			3
#define BTPROTO_BNEP			4
#define BTPROTO_CMTP			5
#define BTPROTO_HIDP			6
#define BTPROTO_AVDTP			7
#define BTPROTO_ISO			8
#define BTPROTO_LAST			BTPROTO_ISO

#define HCI_REQ_DONE			0
#define HCI_REQ_PEND			1
#define HCI_REQ_CANCELED			2

/* Link modes */
#define HCI_LM_ACCEPT			0x8000
#define HCI_LM_MASTER			0x0001
#define HCI_LM_AUTH			0x0002
#define HCI_LM_ENCRYPT			0x0004
#define HCI_LM_TRUSTED			0x0008
#define HCI_LM_RELIABLE			0x0010
#define HCI_LM_SECURE			0x0020
#define HCI_LM_FIPS			0x0040

/* HCI data types */
#define HCI_COMMAND_PKT			0x01
#define HCI_ACLDATA_PKT			0x02
#define HCI_SCODATA_PKT			0x03
#define HCI_EVENT_PKT			0x04
#define HCI_ISODATA_PKT			0x05
#define HCI_DIAG_PKT			0xf0
#define HCI_DRV_PKT			0xf1
#define HCI_VENDOR_PKT			0xff

#define SOL_HCI				0
#define SOL_L2CAP			6
#define SOL_SCO				17
#define SOL_RFCOMM			18

#define BT_SECURITY			4

/* Baseband links */
#define SCO_LINK				0x00
#define ACL_LINK				0x01
#define ESCO_LINK			0x02
/* Low Energy links do not have defined link type. Use invented one */
#define LE_LINK				0x80
#define CIS_LINK				0x82
#define BIS_LINK				0x83
#define PA_LINK				0x84
#define INVALID_LINK			0xff

#define SMP_CMD_MAX			0x0e
#define SMP_PASSKEY_ENTRY_FAILED	0x01
#define SMP_OOB_NOT_AVAIL		0x02
#define SMP_AUTH_REQUIREMENTS		0x03
#define SMP_CONFIRM_FAILED		0x04
#define SMP_PAIRING_NOTSUPP		0x05
#define SMP_ENC_KEY_SIZE			0x06
#define SMP_CMD_NOTSUPP			0x07
#define SMP_UNSPECIFIED			0x08
#define SMP_REPEATED_ATTEMPTS		0x09
#define SMP_INVALID_PARAMS		0x0a
#define SMP_DHKEY_CHECK_FAILED		0x0b
#define SMP_NUMERIC_COMP_FAILED		0x0c
#define SMP_BREDR_PAIRING_IN_PROGRESS	0x0d
#define SMP_CROSS_TRANSP_NOT_ALLOWED	0x0e
#define SMP_KEY_REJECTED			0x0f

#define SMP_MIN_ENC_KEY_SIZE		7
#define SMP_MAX_ENC_KEY_SIZE		16

/* Default LE RPA expiry time, 15 minutes */
#define HCI_DEFAULT_RPA_TIMEOUT		(15 * 60)

#define HCI_MAX_EXT_AD_LENGTH		251
#define HCI_MAX_NAME_LENGTH		248

/* Management interface */
#define DISCOV_TYPE_BREDR		(BIT(BDADDR_BREDR))
#define DISCOV_TYPE_LE			(BIT(BDADDR_LE_PUBLIC) | \
					 BIT(BDADDR_LE_RANDOM))
#define DISCOV_TYPE_INTERLEAVED		(BIT(BDADDR_BREDR) | \
					 BIT(BDADDR_LE_PUBLIC) | \
					 BIT(BDADDR_LE_RANDOM))

/* These LE scan and inquiry parameters were chosen according to LE General
 * Discovery Procedure specification.
 */
#define DISCOV_LE_SCAN_WIN		0x0012 /* 11.25 msec */
#define DISCOV_LE_SCAN_INT		0x0012 /* 11.25 msec */
#define DISCOV_LE_SCAN_INT_FAST		0x0060 /* 60 msec */
#define DISCOV_LE_SCAN_WIN_FAST		0x0030 /* 30 msec */
#define DISCOV_LE_SCAN_INT_CONN		0x0060 /* 60 msec */
#define DISCOV_LE_SCAN_WIN_CONN		0x0060 /* 60 msec */
#define DISCOV_LE_SCAN_INT_SLOW1	0x0800 /* 1.28 sec */
#define DISCOV_LE_SCAN_WIN_SLOW1	0x0012 /* 11.25 msec */
#define DISCOV_LE_SCAN_INT_SLOW2	0x1000 /* 2.56 sec */
#define DISCOV_LE_SCAN_WIN_SLOW2	0x0024 /* 22.5 msec */
#define DISCOV_CODED_SCAN_INT_FAST	0x0120 /* 180 msec */
#define DISCOV_CODED_SCAN_WIN_FAST	0x0090 /* 90 msec */
#define DISCOV_CODED_SCAN_INT_SLOW1	0x1800 /* 3.84 sec */
#define DISCOV_CODED_SCAN_WIN_SLOW1	0x0036 /* 33.75 msec */
#define DISCOV_CODED_SCAN_INT_SLOW2	0x3000 /* 7.68 sec */
#define DISCOV_CODED_SCAN_WIN_SLOW2	0x006c /* 67.5 msec */
#define DISCOV_LE_TIMEOUT		10240	/* msec */
#define DISCOV_INTERLEAVED_TIMEOUT	5120	/* msec */
#define DISCOV_INTERLEAVED_INQUIRY_LEN	0x04
#define DISCOV_BREDR_INQUIRY_LEN	0x08
#define DISCOV_LE_RESTART_DELAY		msecs_to_jiffies(200)	/* msec */
#define DISCOV_LE_FAST_ADV_INT_MIN	0x00A0	/* 100 msec */
#define DISCOV_LE_FAST_ADV_INT_MAX	0x00F0	/* 150 msec */
#define DISCOV_LE_PER_ADV_INT_MIN	0x00A0	/* 200 msec */
#define DISCOV_LE_PER_ADV_INT_MAX	0x00A0	/* 200 msec */
#define DISCOV_LE_ADV_MESH_MIN		0x00A0  /* 100 msec */
#define DISCOV_LE_ADV_MESH_MAX		0x00A0  /* 100 msec */
#define INTERVAL_TO_MS(x)		(((x) * 10) / 0x10)

#define HCI_DRV_STATUS_SUCCESS			0x00
#define HCI_DRV_STATUS_UNSPECIFIED_ERROR	0x01
#define HCI_DRV_STATUS_UNKNOWN_COMMAND		0x02
#define HCI_DRV_STATUS_INVALID_PARAMETERS	0x03

#define HCI_DRV_MAX_DRIVER_NAME_LENGTH		32

#define HCI_MIN_ADV_MONITOR_HANDLE		1
#define HCI_MAX_ADV_MONITOR_NUM_HANDLES		32
#define HCI_MAX_ADV_MONITOR_NUM_PATTERNS		16
#define HCI_ADV_MONITOR_EXT_NONE			1
#define HCI_ADV_MONITOR_EXT_MSFT			2

#define HCI_MAX_SHORT_NAME_LENGTH		10

#define HCI_CONN_HANDLE_MAX			0x0eff
#define HCI_CONN_HANDLE_UNSET(_handle)		(_handle > HCI_CONN_HANDLE_MAX)

/* Default min/max age of connection information (1s/3s) */
#define DEFAULT_CONN_INFO_MIN_AGE		1000
#define DEFAULT_CONN_INFO_MAX_AGE		3000

/* Min encryption key size to match with SMP */
#define HCI_MIN_ENC_KEY_SIZE			7

/* Default LE RPA expiry time, 15 minutes */
#define HCI_DEFAULT_RPA_TIMEOUT			(15 * 60)

#define HCI_LINK_KEY_SIZE			16
#define HCI_MAX_CPB_DATA_SIZE			252

/* Default min/max age of connection information (1s/3s) */
#define DEFAULT_CONN_INFO_MIN_AGE		1000
#define DEFAULT_CONN_INFO_MIN_AGE		1000
/* Default authenticated payload timeout 30s */
#define DEFAULT_AUTH_PAYLOAD_TIMEOUT   		0x0bb8

#define HCI_MAX_PAGES				3

/* The core spec defines 127 as the "not available" value */
#define HCI_TX_POWER_INVALID			127
#define HCI_RSSI_INVALID				127

#define HCI_LE_SET_PHY_1M			0x01
#define HCI_LE_SET_PHY_2M			0x02
#define HCI_LE_SET_PHY_CODED			0x04

#define HCI_OP_LE_SET_EXT_SCAN_PARAMS		0x2041
#define HCI_OP_LE_SET_EXT_SCAN_ENABLE		0x2042

#define HCI_MAX_ADV_INSTANCES			5
#define HCI_DEFAULT_ADV_DURATION		2

#define HCI_ADV_TX_POWER_NO_PREFERENCE		0x7F

#define HCI_OP_WRITE_PAGE_SCAN_TYPE		0x0c47
#define PAGE_SCAN_TYPE_STANDARD			0x00
#define PAGE_SCAN_TYPE_INTERLACED		0x01
#define HCI_OP_READ_RSSI			0x1405

/* HCI device flags */
enum {
	HCI_UP,
	HCI_INIT,
	HCI_RUNNING,

	HCI_PSCAN,
	HCI_ISCAN,
	HCI_AUTH,
	HCI_ENCRYPT,
	HCI_INQUIRY,

	HCI_RAW,

	HCI_RESET,
};

enum hci_discovery_state {
	DISCOVERY_STOPPED,
	DISCOVERY_STARTING,
	DISCOVERY_FINDING,
	DISCOVERY_RESOLVING,
	DISCOVERY_STOPPING,
};

enum hci_devcoredump_pkt_type {
	HCI_DEVCOREDUMP_PKT_INIT,
	HCI_DEVCOREDUMP_PKT_SKB,
	HCI_DEVCOREDUMP_PKT_PATTERN,
	HCI_DEVCOREDUMP_PKT_COMPLETE,
	HCI_DEVCOREDUMP_PKT_ABORT,
};

/* Bitmask of connection flags */
enum hci_conn_flags {
	HCI_CONN_FLAG_REMOTE_WAKEUP = BIT(0),
	HCI_CONN_FLAG_DEVICE_PRIVACY = BIT(1),
	HCI_CONN_FLAG_ADDRESS_RESOLUTION = BIT(2),
	HCI_CONN_FLAG_PAST = BIT(3),
};

/*
 * BR/EDR and/or LE controller flags: the flags defined here should represent
 * states from the controller.
 */
enum {
	HCI_SETUP,
	HCI_CONFIG,
	HCI_DEBUGFS_CREATED,
	HCI_POWERING_DOWN,
	HCI_AUTO_OFF,
	HCI_RFKILLED,
	HCI_MGMT,
	HCI_BONDABLE,
	HCI_SERVICE_CACHE,
	HCI_KEEP_DEBUG_KEYS,
	HCI_USE_DEBUG_KEYS,
	HCI_UNREGISTER,
	HCI_UNCONFIGURED,
	HCI_USER_CHANNEL,
	HCI_EXT_CONFIGURED,
	HCI_LE_ADV,
	HCI_LE_ADV_0,
	HCI_LE_PER_ADV,
	HCI_LE_SCAN,
	HCI_SSP_ENABLED,
	HCI_SC_ENABLED,
	HCI_SC_ONLY,
	HCI_PRIVACY,
	HCI_LIMITED_PRIVACY,
	HCI_RPA_EXPIRED,
	HCI_RPA_RESOLVING,
	HCI_LE_ENABLED,
	HCI_ADVERTISING,
	HCI_ADVERTISING_CONNECTABLE,
	HCI_CONNECTABLE,
	HCI_DISCOVERABLE,
	HCI_LIMITED_DISCOVERABLE,
	HCI_LINK_SECURITY,
	HCI_PERIODIC_INQ,
	HCI_FAST_CONNECTABLE,
	HCI_BREDR_ENABLED,
	HCI_LE_SCAN_INTERRUPTED,
	HCI_WIDEBAND_SPEECH_ENABLED,
	HCI_EVENT_FILTER_CONFIGURED,
	HCI_PA_SYNC,
	HCI_SCO_FLOWCTL,

	HCI_DUT_MODE,
	HCI_VENDOR_DIAG,
	HCI_FORCE_BREDR_SMP,
	HCI_FORCE_STATIC_ADDR,
	HCI_LL_RPA_RESOLUTION,
	HCI_CMD_PENDING,
	HCI_FORCE_NO_MITM,
	HCI_QUALITY_REPORT,
	HCI_OFFLOAD_CODECS_ENABLED,
	HCI_LE_SIMULTANEOUS_ROLES,
	HCI_CMD_DRAIN_WORKQUEUE,

	HCI_MESH_EXPERIMENTAL,
	HCI_MESH,
	HCI_MESH_SENDING,

	__HCI_NUM_FLAGS,
};

/* HCI device quirks */
enum {
	/* When this quirk is set, the HCI Reset command is send when
	 * closing the transport instead of when opening it.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_RESET_ON_CLOSE,

	/* When this quirk is set, the device is turned into a raw-only
	 * device and it will stay in unconfigured state.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_RAW_DEVICE,

	/* When this quirk is set, the buffer sizes reported by
	 * HCI Read Buffer Size command are corrected if invalid.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_FIXUP_BUFFER_SIZE,

	/* When this quirk is set, then a controller that does not
	 * indicate support for Inquiry Result with RSSI is assumed to
	 * support it anyway. Some early Bluetooth 1.2 controllers had
	 * wrongly configured local features that will require forcing
	 * them to enable this mode. Getting RSSI information with the
	 * inquiry responses is preferred since it allows for a better
	 * user experience.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_FIXUP_INQUIRY_MODE,

	/* When this quirk is set, then the HCI Read Local Supported
	 * Commands command is not supported. In general Bluetooth 1.2
	 * and later controllers should support this command. However
	 * some controllers indicate Bluetooth 1.2 support, but do
	 * not support this command.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_BROKEN_LOCAL_COMMANDS,

	/* When this quirk is set, then no stored link key handling
	 * is performed. This is mainly due to the fact that the
	 * HCI Delete Stored Link Key command is advertised, but
	 * not supported.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_BROKEN_STORED_LINK_KEY,

	/* When this quirk is set, an external configuration step
	 * is required and will be indicated with the controller
	 * configuration.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_EXTERNAL_CONFIG,

	/* When this quirk is set, the public Bluetooth address
	 * initially reported by HCI Read BD Address command
	 * is considered invalid. Controller configuration is
	 * required before this device can be used.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_INVALID_BDADDR,

	/* When this quirk is set, the public Bluetooth address
	 * initially reported by HCI Read BD Address command
	 * is considered invalid. The public BD Address can be
	 * specified in the fwnode property 'local-bd-address'.
	 * If this property does not exist or is invalid controller
	 * configuration is required before this device can be used.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_USE_BDADDR_PROPERTY,

	/* When this quirk is set, the Bluetooth Device Address provided by
	 * the 'local-bd-address' fwnode property is incorrectly specified in
	 * big-endian order.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_BDADDR_PROPERTY_BROKEN,

	/* When this quirk is set, the duplicate filtering during
	 * scanning is based on Bluetooth devices addresses. To allow
	 * RSSI based updates, restart scanning if needed.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_STRICT_DUPLICATE_FILTER,

	/* When this quirk is set, LE scan and BR/EDR inquiry is done
	 * simultaneously, otherwise it's interleaved.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_SIMULTANEOUS_DISCOVERY,

	/* When this quirk is set, the enabling of diagnostic mode is
	 * not persistent over HCI Reset. Every time the controller
	 * is brought up it needs to be reprogrammed.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_NON_PERSISTENT_DIAG,

	/* When this quirk is set, setup() would be run after every
	 * open() and not just after the first open().
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 *
	 */
	HCI_QUIRK_NON_PERSISTENT_SETUP,

	/* When this quirk is set, wide band speech is supported by
	 * the driver since no reliable mechanism exist to report
	 * this from the hardware, a driver flag is use to convey
	 * this support
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_WIDEBAND_SPEECH_SUPPORTED,

	/* When this quirk is set consider Sync Flow Control as supported by
	 * the driver.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_SYNC_FLOWCTL_SUPPORTED,

	/* When this quirk is set, the LE states reported through the
	 * HCI_LE_READ_SUPPORTED_STATES are invalid/broken.
	 *
	 * This mechanism is necessary as many controllers have been seen has
	 * having trouble initiating a connectable advertisement despite the
	 * state combination being reported as supported.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_BROKEN_LE_STATES,

	/* When this quirk is set, then erroneous data reporting
	 * is ignored. This is mainly due to the fact that the HCI
	 * Read Default Erroneous Data Reporting command is advertised,
	 * but not supported; these controllers often reply with unknown
	 * command and tend to lock up randomly. Needing a hard reset.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_BROKEN_ERR_DATA_REPORTING,

	/*
	 * When this quirk is set, then the hci_suspend_notifier is not
	 * registered. This is intended for devices which drop completely
	 * from the bus on system-suspend and which will show up as a new
	 * HCI after resume.
	 */
	HCI_QUIRK_NO_SUSPEND_NOTIFIER,

	/*
	 * When this quirk is set, LE tx power is not queried on startup
	 * and the min/max tx power values default to HCI_TX_POWER_INVALID.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_BROKEN_READ_TRANSMIT_POWER,

	/* When this quirk is set, HCI_OP_SET_EVENT_FLT requests with
	 * HCI_FLT_CLEAR_ALL are ignored and event filtering is
	 * completely avoided. A subset of the CSR controller
	 * clones struggle with this and instantly lock up.
	 *
	 * Note that devices using this must (separately) disable
	 * runtime suspend, because event filtering takes place there.
	 */
	HCI_QUIRK_BROKEN_FILTER_CLEAR_ALL,

	/*
	 * When this quirk is set, disables the use of
	 * HCI_OP_ENHANCED_SETUP_SYNC_CONN command to setup SCO connections.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_BROKEN_ENHANCED_SETUP_SYNC_CONN,

	/*
	 * When this quirk is set, the HCI_OP_LE_SET_EXT_SCAN_ENABLE command is
	 * disabled. This is required for some Broadcom controllers which
	 * erroneously claim to support extended scanning.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_BROKEN_EXT_SCAN,

	/*
	 * When this quirk is set, the HCI_OP_GET_MWS_TRANSPORT_CONFIG command is
	 * disabled. This is required for some Broadcom controllers which
	 * erroneously claim to support MWS Transport Layer Configuration.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_BROKEN_MWS_TRANSPORT_CONFIG,

	/* When this quirk is set, max_page for local extended features
	 * is set to 1, even if controller reports higher number. Some
	 * controllers (e.g. RTL8723CS) report more pages, but they
	 * don't actually support features declared there.
	 */
	HCI_QUIRK_BROKEN_LOCAL_EXT_FEATURES_PAGE_2,

	/*
	 * When this quirk is set, the HCI_OP_LE_SET_RPA_TIMEOUT command is
	 * skipped during initialization. This is required for the Actions
	 * Semiconductor ATS2851 based controllers, which erroneously claims
	 * to support it.
	 */
	HCI_QUIRK_BROKEN_SET_RPA_TIMEOUT,

	/*
	 * When this quirk is set, the HCI_OP_LE_EXT_CREATE_CONN command is
	 * disabled. This is required for the Actions Semiconductor ATS2851
	 * based controllers, which erroneously claims to support it.
	 */
	HCI_QUIRK_BROKEN_EXT_CREATE_CONN,

	/*
	 * When this quirk is set, the command WRITE_AUTH_PAYLOAD_TIMEOUT is
	 * skipped. This is required for the Actions Semiconductor ATS2851
	 * based controllers, due to a race condition in pairing process.
	 */
	HCI_QUIRK_BROKEN_WRITE_AUTH_PAYLOAD_TIMEOUT,

	/* When this quirk is set, MSFT extension monitor tracking by
	 * address filter is supported. Since tracking quantity of each
	 * pattern is limited, this feature supports tracking multiple
	 * devices concurrently if controller supports multiple
	 * address filters.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_USE_MSFT_EXT_ADDRESS_FILTER,

	/*
	 * When this quirk is set, LE Coded PHY shall not be used. This is
	 * required for some Intel controllers which erroneously claim to
	 * support it but it causes problems with extended scanning.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_BROKEN_LE_CODED,

	/*
	 * When this quirk is set, the HCI_OP_READ_ENC_KEY_SIZE command is
	 * skipped during an HCI_EV_ENCRYPT_CHANGE event. This is required
	 * for Actions Semiconductor ATS2851 based controllers, which erroneously
	 * claim to support it.
	 */
	HCI_QUIRK_BROKEN_READ_ENC_KEY_SIZE,

	/*
	 * When this quirk is set, the reserved bits of Primary/Secondary_PHY
	 * inside the LE Extended Advertising Report events are discarded.
	 * This is required for some Apple/Broadcom controllers which
	 * abuse these reserved bits for unrelated flags.
	 *
	 * This quirk can be set before hci_register_dev is called or
	 * during the hci_dev->setup vendor callback.
	 */
	HCI_QUIRK_FIXUP_LE_EXT_ADV_REPORT_PHY,

	/* When this quirk is set, the HCI_OP_READ_VOICE_SETTING command is
	 * skipped. This is required for a subset of the CSR controller clones
	 * which erroneously claim to support it.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_BROKEN_READ_VOICE_SETTING,

	/* When this quirk is set, the HCI_OP_READ_PAGE_SCAN_TYPE command is
	 * skipped. This is required for a subset of the CSR controller clones
	 * which erroneously claim to support it.
	 *
	 * This quirk must be set before hci_register_dev is called.
	 */
	HCI_QUIRK_BROKEN_READ_PAGE_SCAN_TYPE,

	__HCI_NUM_QUIRKS,
};

typedef void (*hci_req_complete_t)(struct hci_dev *hci_dev, u8 status, u16 opcode);
typedef void (*hci_req_complete_skb_t)(struct hci_dev *hci_dev, u8 status, u16 opcode, struct sk_buff *skb);

typedef void (*coredump_t)(struct hci_dev *hci_dev);
typedef void (*dmp_hdr_t)(struct hci_dev *hci_dev, struct sk_buff *skb);
typedef void (*notify_change_t)(struct hci_dev *hci_dev, int state);

typedef int (*hci_cmd_sync_work_func_t)(struct hci_dev *hci_dev, void *data);
typedef void (*hci_cmd_sync_work_destroy_t)(struct hci_dev *hci_dev, void *data, int err);

/* BD Address */
typedef struct {
	__u8 b[6];
} __packed bdaddr_t;

struct hci_command_hdr {
	__le16	opcode;		/* OCF & OGF */
	__u8	plen;
} __packed;

struct hci_event_hdr {
	__u8	evt;
	__u8	plen;
} __packed;

struct hci_acl_hdr {
	__le16	handle;		/* Handle & Flags(PB, BC) */
	__le16	dlen;
} __packed;

struct hci_sco_hdr {
	__le16	handle;
	__u8	dlen;
} __packed;

struct hci_iso_hdr {
	__le16	handle;
	__le16	dlen;
	__u8	data[];
} __packed;

struct hci_conn_hash {
	struct list_head list;
	unsigned int     acl_num;
	unsigned int     sco_num;
	unsigned int     cis_num;
	unsigned int     bis_num;
	unsigned int     pa_num;
	unsigned int     le_num;
	unsigned int     le_num_peripheral;
};

struct hci_conn {
	struct list_head list;
	/* ... */
};

/* ----- HCI callbacks ----- */
struct hci_cb {
	struct list_head list;
	char *name;
	void (*connect_cfm)(struct hci_conn *conn, __u8 status);
	void (*disconn_cfm)(struct hci_conn *conn, __u8 status);
	void (*security_cfm)(struct hci_conn *conn, __u8 status, __u8 encrypt);
	void (*key_change_cfm)(struct hci_conn *conn, __u8 status);
	void (*role_switch_cfm)(struct hci_conn *conn, __u8 status, __u8 role);
};

struct hci_request {
	struct hci_dev		*hci_dev;
	struct sk_buff_head	cmd_q;

	/* If something goes wrong when building the HCI request, the error
	 * value is stored in this field.
	 */
	int			err;
};

struct discovery_state {
	int			type;
	enum hci_discovery_state state;
	struct list_head	all;	/* All devices found during inquiry */
	struct list_head	unknown;	/* Name state not known */
	struct list_head	resolve;	/* Name needs to be resolved */
	__u32			timestamp;
	bdaddr_t		last_adv_addr;
	u8			last_adv_addr_type;
	s8			last_adv_rssi;
	u32			last_adv_flags;
	u8			last_adv_data[HCI_MAX_EXT_AD_LENGTH];
	u8			last_adv_data_len;
	bool			report_invalid_rssi;
	bool			result_filtering;
	bool			limited;
	s8			rssi;
	u16			uuid_count;
	u8			(*uuids)[16];
	unsigned long		name_resolve_timeout;
	u32			lock;
};

struct hci_drv_handler {
	int (*func)(struct hci_dev *hci_dev, void *data, u16 data_len);
	int data_len;
};

struct hci_drv {
	int common_handler_count;
	const struct hci_drv_handler *common_handlers;

	int specific_handler_count;
	const struct hci_drv_handler *specific_handlers;
};

struct l2cap_user {
	struct list_head list;
	int (*probe) (struct l2cap_conn *conn, struct l2cap_user *user);
	void (*remove) (struct l2cap_conn *conn, struct l2cap_user *user);
};

struct l2cap_ctrl {
	u8	sframe:1,
		poll:1,
		final:1,
		fcs:1,
		sar:2,
		super:2;

	u16	reqseq;
	u16	txseq;
	u8	retries;
	__le16  psm;
	bdaddr_t bdaddr;
	struct l2cap_chan *chan;
};

struct hci_ctrl {
	struct sock *sk;
	u16 opcode;
	u8 req_flags;
	u8 req_event;
	union {
		hci_req_complete_t req_complete;
		hci_req_complete_skb_t req_complete_skb;
	};
};

struct mgmt_ctrl {
	struct hci_dev *hci_dev;
	u16 opcode;
};

struct bt_skb_cb {
	u8 pkt_type;
	u8 force_active;
	u16 expect;
	u16 pkt_seqnum;
	u8 incoming:1;
	u8 pkt_status:2;
	union {
		struct l2cap_ctrl l2cap;
		struct hci_ctrl hci;
		struct mgmt_ctrl mgmt;
	};
};

struct hci_devcoredump_skb_cb {
	u16 pkt_type;
};

struct hci_devcoredump_skb_pattern {
	u8 pattern;
	u32 len;
} __packed;

/* struct hci_devcoredump - Devcoredump state
 *
 * @supported: Indicates if FW dump collection is supported by driver
 * @state: Current state of dump collection
 * @timeout: Indicates a timeout for collecting the devcoredump
 *
 * @alloc_size: Total size of the dump
 * @head: Start of the dump
 * @tail: Pointer to current end of dump
 * @end: head + alloc_size for easy comparisons
 *
 * @dump_q: Dump queue for state machine to process
 * @dump_rx: Devcoredump state machine work
 * @dump_timeout: Devcoredump timeout work
 *
 * @coredump: Called from the driver's .coredump() function.
 * @dmp_hdr: Create a dump header to identify controller/fw/driver info
 * @notify_change: Notify driver when devcoredump state has changed
 */
struct hci_devcoredump {
	bool		supported;

	enum devcoredump_state {
		HCI_DEVCOREDUMP_IDLE,
		HCI_DEVCOREDUMP_ACTIVE,
		HCI_DEVCOREDUMP_DONE,
		HCI_DEVCOREDUMP_ABORT,
		HCI_DEVCOREDUMP_TIMEOUT,
	} state;

	unsigned long	timeout;

	int		alloc_size;
	char		*head;
	char		*tail;
	char		*end;

	struct sk_buff_head	dump_q;
	struct work_struct	dump_rx;
	struct delayed_work	dump_timeout;

	coredump_t		coredump;
	dmp_hdr_t		dmp_hdr;
	notify_change_t		notify_change;
};

/* -----  HCI Commands ---- */
#define HCI_OP_NOP				0x0000
#define HCI_OP_INQUIRY				0x0401
struct hci_cp_inquiry {
	__u8     lap[3];
	__u8     length;
	__u8     num_rsp;
} __packed;

#define HCI_OP_INQUIRY_CANCEL			0x0402
#define HCI_OP_PERIODIC_INQ			0x0403
#define HCI_OP_EXIT_PERIODIC_INQ		0x0404
#define HCI_OP_CREATE_CONN			0x0405

#define HCI_OP_SET_EVENT_MASK			0x0c01
#define HCI_OP_RESET				0x0c03
#define HCI_OP_SET_EVENT_FLT			0x0c05

#define HCI_OP_READ_LOCAL_NAME			0x0c14
struct hci_rp_read_local_name {
	__u8     status;
	__u8     name[HCI_MAX_NAME_LENGTH];
} __packed;

#define HCI_OP_READ_BUFFER_SIZE		0x1005
struct hci_rp_read_buffer_size {
	__u8     status;
	__le16   acl_mtu;
	__u8     sco_mtu;
	__le16   acl_max_pkt;
	__le16   sco_max_pkt;
} __packed;

#define HCI_OP_READ_BD_ADDR		0x1009
struct hci_rp_read_bd_addr {
	__u8     status;
	bdaddr_t bdaddr;
} __packed;

struct hci_cp_create_conn {
	bdaddr_t bdaddr;
	__le16   pkt_type;
	__u8     pscan_rep_mode;
	__u8     pscan_mode;
	__le16   clock_offset;
	__u8     role_switch;
} __packed;

#define HCI_OP_DISCONNECT			0x0406
struct hci_cp_disconnect {
	__le16   handle;
	__u8     reason;
} __packed;

#define HCI_OP_ADD_SCO				0x0407
struct hci_cp_add_sco {
	__le16   handle;
	__le16   pkt_type;
} __packed;

#define HCI_OP_CREATE_CONN_CANCEL		0x0408
struct hci_cp_create_conn_cancel {
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_ACCEPT_CONN_REQ			0x0409
struct hci_cp_accept_conn_req {
	bdaddr_t bdaddr;
	__u8     role;
} __packed;

#define HCI_OP_REJECT_CONN_REQ			0x040a
struct hci_cp_reject_conn_req {
	bdaddr_t bdaddr;
	__u8     reason;
} __packed;

#define HCI_OP_LINK_KEY_REPLY			0x040b
struct hci_cp_link_key_reply {
	bdaddr_t bdaddr;
	__u8     link_key[HCI_LINK_KEY_SIZE];
} __packed;

#define HCI_OP_LINK_KEY_NEG_REPLY		0x040c
struct hci_cp_link_key_neg_reply {
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_PIN_CODE_REPLY			0x040d
struct hci_cp_pin_code_reply {
	bdaddr_t bdaddr;
	__u8     pin_len;
	__u8     pin_code[16];
} __packed;
struct hci_rp_pin_code_reply {
	__u8     status;
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_PIN_CODE_NEG_REPLY		0x040e
struct hci_cp_pin_code_neg_reply {
	bdaddr_t bdaddr;
} __packed;
struct hci_rp_pin_code_neg_reply {
	__u8     status;
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_CHANGE_CONN_PTYPE		0x040f
struct hci_cp_change_conn_ptype {
	__le16   handle;
	__le16   pkt_type;
} __packed;

#define HCI_OP_AUTH_REQUESTED			0x0411
struct hci_cp_auth_requested {
	__le16   handle;
} __packed;

#define HCI_OP_SET_CONN_ENCRYPT			0x0413
struct hci_cp_set_conn_encrypt {
	__le16   handle;
	__u8     encrypt;
} __packed;

#define HCI_OP_CHANGE_CONN_LINK_KEY		0x0415
struct hci_cp_change_conn_link_key {
	__le16   handle;
} __packed;

#define HCI_OP_REMOTE_NAME_REQ			0x0419
struct hci_cp_remote_name_req {
	bdaddr_t bdaddr;
	__u8     pscan_rep_mode;
	__u8     pscan_mode;
	__le16   clock_offset;
} __packed;

#define HCI_OP_REMOTE_NAME_REQ_CANCEL		0x041a
struct hci_cp_remote_name_req_cancel {
	bdaddr_t bdaddr;
} __packed;

struct hci_rp_remote_name_req_cancel {
	__u8     status;
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_READ_REMOTE_FEATURES		0x041b
struct hci_cp_read_remote_features {
	__le16   handle;
} __packed;

#define HCI_OP_READ_REMOTE_EXT_FEATURES		0x041c
struct hci_cp_read_remote_ext_features {
	__le16   handle;
	__u8     page;
} __packed;

#define HCI_OP_READ_REMOTE_VERSION		0x041d
struct hci_cp_read_remote_version {
	__le16   handle;
} __packed;

#define HCI_OP_READ_CLOCK_OFFSET		0x041f
struct hci_cp_read_clock_offset {
	__le16   handle;
} __packed;

#define HCI_OP_SETUP_SYNC_CONN			0x0428
struct hci_cp_setup_sync_conn {
	__le16   handle;
	__le32   tx_bandwidth;
	__le32   rx_bandwidth;
	__le16   max_latency;
	__le16   voice_setting;
	__u8     retrans_effort;
	__le16   pkt_type;
} __packed;

#define HCI_OP_ACCEPT_SYNC_CONN_REQ		0x0429
struct hci_cp_accept_sync_conn_req {
	bdaddr_t bdaddr;
	__le32   tx_bandwidth;
	__le32   rx_bandwidth;
	__le16   max_latency;
	__le16   content_format;
	__u8     retrans_effort;
	__le16   pkt_type;
} __packed;

#define HCI_OP_REJECT_SYNC_CONN_REQ		0x042a
struct hci_cp_reject_sync_conn_req {
	bdaddr_t bdaddr;
	__u8     reason;
} __packed;

#define HCI_OP_IO_CAPABILITY_REPLY		0x042b
struct hci_cp_io_capability_reply {
	bdaddr_t bdaddr;
	__u8     capability;
	__u8     oob_data;
	__u8     authentication;
} __packed;

#define HCI_OP_USER_CONFIRM_REPLY		0x042c
struct hci_cp_user_confirm_reply {
	bdaddr_t bdaddr;
} __packed;
struct hci_rp_user_confirm_reply {
	__u8     status;
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_USER_CONFIRM_NEG_REPLY		0x042d

#define HCI_OP_USER_PASSKEY_REPLY		0x042e
struct hci_cp_user_passkey_reply {
	bdaddr_t bdaddr;
	__le32	passkey;
} __packed;

#define HCI_OP_USER_PASSKEY_NEG_REPLY		0x042f

#define HCI_OP_REMOTE_OOB_DATA_REPLY		0x0430
struct hci_cp_remote_oob_data_reply {
	bdaddr_t bdaddr;
	__u8     hash[16];
	__u8     rand[16];
} __packed;

#define HCI_OP_REMOTE_OOB_DATA_NEG_REPLY	0x0433
struct hci_cp_remote_oob_data_neg_reply {
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_IO_CAPABILITY_NEG_REPLY		0x0434
struct hci_cp_io_capability_neg_reply {
	bdaddr_t bdaddr;
	__u8     reason;
} __packed;

#define HCI_OP_ENHANCED_SETUP_SYNC_CONN		0x043d
struct hci_coding_format {
	__u8	id;
	__le16	cid;
	__le16	vid;
} __packed;

struct hci_drv_cmd_hdr {
	__le16	opcode;
	__le16	len;
} __packed;

struct hci_drv_ev_hdr {
	__le16	opcode;
	__le16	len;
} __packed;

#define HCI_DRV_EV_CMD_STATUS			0x0000
struct hci_drv_ev_cmd_status {
	__le16	opcode;
	__u8	status;
} __packed;

#define HCI_DRV_EV_CMD_COMPLETE			0x0001
struct hci_drv_ev_cmd_complete {
	__le16	opcode;
	__u8	status;
	__u8	data[];
} __packed;


#define HCI_OP_LE_SET_EVENT_MASK	0x2001
struct hci_cp_le_set_event_mask {
	__u8     mask[8];
} __packed;

/* BLUETOOTH CORE SPECIFICATION Version 5.4 | Vol 4, Part E
 * 7.8.2 LE Read Buffer Size command
 * MAX_LE_MTU is 0xffff.
 * 0 is also valid. It means that no dedicated LE Buffer exists.
 * It should use the HCI_Read_Buffer_Size command and mtu is shared
 * between BR/EDR and LE.
 */
#define HCI_MIN_LE_MTU 0x001b

#define HCI_OP_LE_READ_BUFFER_SIZE	0x2002
struct hci_rp_le_read_buffer_size {
	__u8     status;
	__le16   le_mtu;
	__u8     le_max_pkt;
} __packed;

#define HCI_OP_LE_READ_LOCAL_FEATURES	0x2003
struct hci_rp_le_read_local_features {
	__u8     status;
	__u8     features[8];
} __packed;

#define HCI_OP_LE_SET_RANDOM_ADDR	0x2005

#define HCI_OP_LE_SET_ADV_PARAM		0x2006
struct hci_cp_le_set_adv_param {
	__le16   min_interval;
	__le16   max_interval;
	__u8     type;
	__u8     own_address_type;
	__u8     direct_addr_type;
	bdaddr_t direct_addr;
	__u8     channel_map;
	__u8     filter_policy;
} __packed;

#define HCI_OP_LE_READ_ADV_TX_POWER	0x2007
struct hci_rp_le_read_adv_tx_power {
	__u8	status;
	__s8	tx_power;
} __packed;

#define HCI_MAX_AD_LENGTH		31

#define HCI_OP_LE_SET_ADV_DATA		0x2008
struct hci_cp_le_set_adv_data {
	__u8	length;
	__u8	data[HCI_MAX_AD_LENGTH];
} __packed;

#define HCI_OP_LE_SET_SCAN_RSP_DATA	0x2009
struct hci_cp_le_set_scan_rsp_data {
	__u8	length;
	__u8	data[HCI_MAX_AD_LENGTH];
} __packed;

#define HCI_OP_LE_SET_ADV_ENABLE	0x200a

#define LE_SCAN_PASSIVE			0x00
#define LE_SCAN_ACTIVE			0x01

#define HCI_OP_LE_SET_SCAN_PARAM	0x200b
struct hci_cp_le_set_scan_param {
	__u8    type;
	__le16  interval;
	__le16  window;
	__u8    own_address_type;
	__u8    filter_policy;
} __packed;

#define LE_SCAN_DISABLE			0x00
#define LE_SCAN_ENABLE			0x01
#define LE_SCAN_FILTER_DUP_DISABLE	0x00
#define LE_SCAN_FILTER_DUP_ENABLE	0x01

#define HCI_OP_LE_SET_SCAN_ENABLE	0x200c
struct hci_cp_le_set_scan_enable {
	__u8     enable;
	__u8     filter_dup;
} __packed;

#define HCI_LE_USE_PEER_ADDR		0x00
#define HCI_LE_USE_ACCEPT_LIST		0x01

#define HCI_OP_LE_CREATE_CONN		0x200d
struct hci_cp_le_create_conn {
	__le16   scan_interval;
	__le16   scan_window;
	__u8     filter_policy;
	__u8     peer_addr_type;
	bdaddr_t peer_addr;
	__u8     own_address_type;
	__le16   conn_interval_min;
	__le16   conn_interval_max;
	__le16   conn_latency;
	__le16   supervision_timeout;
	__le16   min_ce_len;
	__le16   max_ce_len;
} __packed;

#define HCI_OP_LE_CREATE_CONN_CANCEL	0x200e

#define HCI_OP_LE_READ_ACCEPT_LIST_SIZE	0x200f
struct hci_rp_le_read_accept_list_size {
	__u8	status;
	__u8	size;
} __packed;

#define HCI_OP_LE_CLEAR_ACCEPT_LIST	0x2010

#define HCI_OP_LE_ADD_TO_ACCEPT_LIST	0x2011
struct hci_cp_le_add_to_accept_list {
	__u8     bdaddr_type;
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_LE_DEL_FROM_ACCEPT_LIST	0x2012
struct hci_cp_le_del_from_accept_list {
	__u8     bdaddr_type;
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_LE_CONN_UPDATE		0x2013
struct hci_cp_le_conn_update {
	__le16   handle;
	__le16   conn_interval_min;
	__le16   conn_interval_max;
	__le16   conn_latency;
	__le16   supervision_timeout;
	__le16   min_ce_len;
	__le16   max_ce_len;
} __packed;

#define HCI_OP_LE_READ_REMOTE_FEATURES	0x2016
struct hci_cp_le_read_remote_features {
	__le16	 handle;
} __packed;

#define HCI_OP_LE_START_ENC		0x2019
struct hci_cp_le_start_enc {
	__le16	handle;
	__le64	rand;
	__le16	ediv;
	__u8	ltk[16];
} __packed;

#define HCI_OP_LE_LTK_REPLY		0x201a
struct hci_cp_le_ltk_reply {
	__le16	handle;
	__u8	ltk[16];
} __packed;
struct hci_rp_le_ltk_reply {
	__u8	status;
	__le16	handle;
} __packed;

#define HCI_OP_LE_LTK_NEG_REPLY		0x201b
struct hci_cp_le_ltk_neg_reply {
	__le16	handle;
} __packed;
struct hci_rp_le_ltk_neg_reply {
	__u8	status;
	__le16	handle;
} __packed;

#define HCI_OP_LE_READ_SUPPORTED_STATES	0x201c
struct hci_rp_le_read_supported_states {
	__u8	status;
	__u8	le_states[8];
} __packed;

#define HCI_OP_LE_CONN_PARAM_REQ_REPLY	0x2020
struct hci_cp_le_conn_param_req_reply {
	__le16	handle;
	__le16	interval_min;
	__le16	interval_max;
	__le16	latency;
	__le16	timeout;
	__le16	min_ce_len;
	__le16	max_ce_len;
} __packed;

#define HCI_OP_LE_CONN_PARAM_REQ_NEG_REPLY	0x2021
struct hci_cp_le_conn_param_req_neg_reply {
	__le16	handle;
	__u8	reason;
} __packed;

#define HCI_OP_LE_SET_DATA_LEN		0x2022
struct hci_cp_le_set_data_len {
	__le16	handle;
	__le16	tx_len;
	__le16	tx_time;
} __packed;
struct hci_rp_le_set_data_len {
	__u8	status;
	__le16	handle;
} __packed;

#define HCI_OP_LE_READ_DEF_DATA_LEN	0x2023
struct hci_rp_le_read_def_data_len {
	__u8	status;
	__le16	tx_len;
	__le16	tx_time;
} __packed;

#define HCI_OP_LE_WRITE_DEF_DATA_LEN	0x2024
struct hci_cp_le_write_def_data_len {
	__le16	tx_len;
	__le16	tx_time;
} __packed;

#define HCI_OP_LE_ADD_TO_RESOLV_LIST	0x2027
struct hci_cp_le_add_to_resolv_list {
	__u8	 bdaddr_type;
	bdaddr_t bdaddr;
	__u8	 peer_irk[16];
	__u8	 local_irk[16];
} __packed;

#define HCI_OP_LE_DEL_FROM_RESOLV_LIST	0x2028
struct hci_cp_le_del_from_resolv_list {
	__u8	 bdaddr_type;
	bdaddr_t bdaddr;
} __packed;

#define HCI_OP_LE_CLEAR_RESOLV_LIST	0x2029

#define HCI_OP_LE_READ_RESOLV_LIST_SIZE	0x202a
struct hci_rp_le_read_resolv_list_size {
	__u8	status;
	__u8	size;
} __packed;

#define HCI_OP_LE_SET_ADDR_RESOLV_ENABLE 0x202d

#define HCI_OP_LE_SET_RPA_TIMEOUT	0x202e

#define HCI_OP_LE_READ_MAX_DATA_LEN	0x202f
struct hci_rp_le_read_max_data_len {
	__u8	status;
	__le16	tx_len;
	__le16	tx_time;
	__le16	rx_len;
	__le16	rx_time;
} __packed;

#define HCI_OP_LE_SET_DEFAULT_PHY	0x2031
struct hci_cp_le_set_default_phy {
	__u8    all_phys;
	__u8    tx_phys;
	__u8    rx_phys;
} __packed;

#define HCI_LE_SET_PHY_1M		0x01
#define HCI_LE_SET_PHY_2M		0x02
#define HCI_LE_SET_PHY_CODED		0x04

#define HCI_OP_LE_SET_PHY		0x2032
struct hci_cp_le_set_phy {
	__le16  handle;
	__u8    all_phys;
	__u8    tx_phys;
	__u8    rx_phys;
	__le16  phy_opts;
} __packed;

#define HCI_OP_LE_SET_EXT_SCAN_PARAMS   0x2041
struct hci_cp_le_set_ext_scan_params {
	__u8    own_addr_type;
	__u8    filter_policy;
	__u8    scanning_phys;
	__u8    data[];
} __packed;

#define LE_SCAN_PHY_1M		0x01
#define LE_SCAN_PHY_2M		0x02
#define LE_SCAN_PHY_CODED	0x04

struct hci_cp_le_scan_phy_params {
	__u8    type;
	__le16  interval;
	__le16  window;
} __packed;

#define HCI_OP_LE_SET_EXT_SCAN_ENABLE   0x2042
struct hci_cp_le_set_ext_scan_enable {
	__u8    enable;
	__u8    filter_dup;
	__le16  duration;
	__le16  period;
} __packed;

#define HCI_OP_LE_EXT_CREATE_CONN    0x2043
struct hci_cp_le_ext_create_conn {
	__u8      filter_policy;
	__u8      own_addr_type;
	__u8      peer_addr_type;
	bdaddr_t  peer_addr;
	__u8      phys;
	__u8      data[];
} __packed;

struct hci_cp_le_ext_conn_param {
	__le16 scan_interval;
	__le16 scan_window;
	__le16 conn_interval_min;
	__le16 conn_interval_max;
	__le16 conn_latency;
	__le16 supervision_timeout;
	__le16 min_ce_len;
	__le16 max_ce_len;
} __packed;

#define HCI_OP_LE_PA_CREATE_SYNC	0x2044
struct hci_cp_le_pa_create_sync {
	__u8      options;
	__u8      sid;
	__u8      addr_type;
	bdaddr_t  addr;
	__le16    skip;
	__le16    sync_timeout;
	__u8      sync_cte_type;
} __packed;

#define HCI_OP_LE_PA_CREATE_SYNC_CANCEL	0x2045

#define HCI_OP_LE_PA_TERM_SYNC		0x2046
struct hci_cp_le_pa_term_sync {
	__le16    handle;
} __packed;

#define HCI_OP_LE_READ_NUM_SUPPORTED_ADV_SETS	0x203b
struct hci_rp_le_read_num_supported_adv_sets {
	__u8  status;
	__u8  num_of_sets;
} __packed;

#define HCI_OP_LE_SET_EXT_ADV_PARAMS		0x2036
struct hci_cp_le_set_ext_adv_params {
	__u8      handle;
	__le16    evt_properties;
	__u8      min_interval[3];
	__u8      max_interval[3];
	__u8      channel_map;
	__u8      own_addr_type;
	__u8      peer_addr_type;
	bdaddr_t  peer_addr;
	__u8      filter_policy;
	__u8      tx_power;
	__u8      primary_phy;
	__u8      secondary_max_skip;
	__u8      secondary_phy;
	__u8      sid;
	__u8      notif_enable;
} __packed;

#define HCI_ADV_PHY_1M		0X01
#define HCI_ADV_PHY_2M		0x02
#define HCI_ADV_PHY_CODED	0x03

struct hci_rp_le_set_ext_adv_params {
	__u8  status;
	__u8  tx_power;
} __packed;

struct hci_cp_ext_adv_set {
	__u8  handle;
	__le16 duration;
	__u8  max_events;
} __packed;

#define HCI_MAX_EXT_AD_LENGTH	251

#define HCI_OP_LE_SET_EXT_ADV_DATA		0x2037
struct hci_cp_le_set_ext_adv_data {
	__u8  handle;
	__u8  operation;
	__u8  frag_pref;
	__u8  length;
	__u8  data[] __counted_by(length);
} __packed;

#define HCI_OP_LE_SET_EXT_SCAN_RSP_DATA		0x2038
struct hci_cp_le_set_ext_scan_rsp_data {
	__u8  handle;
	__u8  operation;
	__u8  frag_pref;
	__u8  length;
	__u8  data[] __counted_by(length);
} __packed;

#define HCI_OP_LE_SET_EXT_ADV_ENABLE		0x2039
struct hci_cp_le_set_ext_adv_enable {
	__u8  enable;
	__u8  num_of_sets;
	__u8  data[];
} __packed;

#define HCI_OP_LE_SET_PER_ADV_PARAMS		0x203e
struct hci_cp_le_set_per_adv_params {
	__u8      handle;
	__le16    min_interval;
	__le16    max_interval;
	__le16    periodic_properties;
} __packed;

#define HCI_MAX_PER_AD_LENGTH	252
#define HCI_MAX_PER_AD_TOT_LEN	1650

#define HCI_OP_LE_SET_PER_ADV_DATA		0x203f
struct hci_cp_le_set_per_adv_data {
	__u8  handle;
	__u8  operation;
	__u8  length;
	__u8  data[] __counted_by(length);
} __packed;

#define HCI_OP_LE_SET_PER_ADV_ENABLE		0x2040
struct hci_cp_le_set_per_adv_enable {
	__u8  enable;
	__u8  handle;
} __packed;

#define LE_SET_ADV_DATA_OP_COMPLETE	0x03

#define LE_SET_ADV_DATA_NO_FRAG		0x01

#define HCI_OP_LE_REMOVE_ADV_SET	0x203c

#define HCI_OP_LE_CLEAR_ADV_SETS	0x203d

#define HCI_OP_LE_SET_ADV_SET_RAND_ADDR	0x2035
struct hci_cp_le_set_adv_set_rand_addr {
	__u8  handle;
	bdaddr_t  bdaddr;
} __packed;

#define HCI_OP_LE_READ_TRANSMIT_POWER	0x204b
struct hci_rp_le_read_transmit_power {
	__u8  status;
	__s8  min_le_tx_power;
	__s8  max_le_tx_power;
} __packed;

#define HCI_NETWORK_PRIVACY		0x00
#define HCI_DEVICE_PRIVACY		0x01

#define HCI_OP_LE_SET_PRIVACY_MODE	0x204e
struct hci_cp_le_set_privacy_mode {
	__u8  bdaddr_type;
	bdaddr_t  bdaddr;
	__u8  mode;
} __packed;

#define HCI_OP_LE_PAST			0x205a
struct hci_cp_le_past {
	__le16 handle;
	__le16 service_data;
	__le16 sync_handle;
} __packed;

struct hci_rp_le_past {
	__u8   status;
	__le16 handle;
} __packed;

#define HCI_OP_LE_PAST_SET_INFO		0x205b
struct hci_cp_le_past_set_info {
	__le16 handle;
	__le16 service_data;
	__u8   adv_handle;
} __packed;

struct hci_rp_le_past_set_info {
	__u8   status;
	__le16 handle;
} __packed;

#define HCI_OP_LE_PAST_PARAMS		0x205c
struct hci_cp_le_past_params {
	__le16  handle;
	__u8    mode;
	__le16  skip;
	__le16  sync_timeout;
	__u8    cte_type;
} __packed;

struct hci_rp_le_past_params {
	__u8   status;
	__le16 handle;
} __packed;

#define HCI_OP_LE_READ_BUFFER_SIZE_V2	0x2060
struct hci_rp_le_read_buffer_size_v2 {
	__u8    status;
	__le16  acl_mtu;
	__u8    acl_max_pkt;
	__le16  iso_mtu;
	__u8    iso_max_pkt;
} __packed;

#define HCI_OP_LE_READ_ISO_TX_SYNC		0x2061
struct hci_cp_le_read_iso_tx_sync {
	__le16  handle;
} __packed;

struct hci_rp_le_read_iso_tx_sync {
	__u8    status;
	__le16  handle;
	__le16  seq;
	__le32  imestamp;
	__u8    offset[3];
} __packed;

#define HCI_OP_LE_SET_CIG_PARAMS		0x2062
struct hci_cis_params {
	__u8    cis_id;
	__le16  c_sdu;
	__le16  p_sdu;
	__u8    c_phys;
	__u8    p_phys;
	__u8    c_rtn;
	__u8    p_rtn;
} __packed;

struct hci_cp_le_set_cig_params {
	__u8    cig_id;
	__u8    c_interval[3];
	__u8    p_interval[3];
	__u8    sca;
	__u8    packing;
	__u8    framing;
	__le16  c_latency;
	__le16  p_latency;
	__u8    num_cis;
	struct hci_cis_params cis[] __counted_by(num_cis);
} __packed;

struct hci_rp_le_set_cig_params {
	__u8    status;
	__u8    cig_id;
	__u8    num_handles;
	__le16  handle[];
} __packed;

#define HCI_OP_LE_CREATE_CIS			0x2064
struct hci_cis {
	__le16  cis_handle;
	__le16  acl_handle;
} __packed;

struct hci_cp_le_create_cis {
	__u8    num_cis;
	struct hci_cis cis[] __counted_by(num_cis);
} __packed;

#define HCI_OP_LE_REMOVE_CIG			0x2065
struct hci_cp_le_remove_cig {
	__u8    cig_id;
} __packed;

#define HCI_OP_LE_ACCEPT_CIS			0x2066
struct hci_cp_le_accept_cis {
	__le16  handle;
} __packed;

#define HCI_OP_LE_REJECT_CIS			0x2067
struct hci_cp_le_reject_cis {
	__le16  handle;
	__u8    reason;
} __packed;

#define HCI_OP_LE_CREATE_BIG			0x2068
struct hci_bis {
	__u8    sdu_interval[3];
	__le16  sdu;
	__le16  latency;
	__u8    rtn;
	__u8    phy;
	__u8    packing;
	__u8    framing;
	__u8    encryption;
	__u8    bcode[16];
} __packed;

struct hci_cp_le_create_big {
	__u8    handle;
	__u8    adv_handle;
	__u8    num_bis;
	struct hci_bis bis;
} __packed;

#define HCI_OP_LE_TERM_BIG			0x206a
struct hci_cp_le_term_big {
	__u8    handle;
	__u8    reason;
} __packed;

#define HCI_OP_LE_BIG_CREATE_SYNC		0x206b
struct hci_cp_le_big_create_sync {
	__u8    handle;
	__le16  sync_handle;
	__u8    encryption;
	__u8    bcode[16];
	__u8    mse;
	__le16  timeout;
	__u8    num_bis;
	__u8    bis[] __counted_by(num_bis);
} __packed;

#define HCI_OP_LE_BIG_TERM_SYNC			0x206c
struct hci_cp_le_big_term_sync {
	__u8    handle;
} __packed;

#define HCI_OP_LE_SETUP_ISO_PATH		0x206e
struct hci_cp_le_setup_iso_path {
	__le16  handle;
	__u8    direction;
	__u8    path;
	__u8    codec;
	__le16  codec_cid;
	__le16  codec_vid;
	__u8    delay[3];
	__u8    codec_cfg_len;
	__u8    codec_cfg[];
} __packed;

struct hci_rp_le_setup_iso_path {
	__u8    status;
	__le16  handle;
} __packed;

#define HCI_OP_LE_SET_HOST_FEATURE		0x2074
struct hci_cp_le_set_host_feature {
	__u8     bit_number;
	__u8     bit_value;
} __packed;

#define HCI_OP_LE_READ_ALL_LOCAL_FEATURES	0x2087
struct hci_rp_le_read_all_local_features {
	__u8    status;
	__u8    page;
	__u8    features[248];
} __packed;

#define HCI_OP_LE_READ_ALL_REMOTE_FEATURES	0x2088
struct hci_cp_le_read_all_remote_features {
	__le16	 handle;
	__u8	 pages;
} __packed;

/* Channel Sounding Commands */
#define HCI_OP_LE_CS_RD_LOCAL_SUPP_CAP	0x2089
struct hci_rp_le_cs_rd_local_supp_cap {
	__u8	status;
	__u8	num_config_supported;
	__le16	max_consecutive_procedures_supported;
	__u8	num_antennas_supported;
	__u8	max_antenna_paths_supported;
	__u8	roles_supported;
	__u8	modes_supported;
	__u8	rtt_capability;
	__u8	rtt_aa_only_n;
	__u8	rtt_sounding_n;
	__u8	rtt_random_payload_n;
	__le16	nadm_sounding_capability;
	__le16	nadm_random_capability;
	__u8	cs_sync_phys_supported;
	__le16	subfeatures_supported;
	__le16	t_ip1_times_supported;
	__le16	t_ip2_times_supported;
	__le16	t_fcs_times_supported;
	__le16	t_pm_times_supported;
	__u8	t_sw_time_supported;
	__u8	tx_snr_capability;
} __packed;

#define HCI_OP_LE_CS_RD_RMT_SUPP_CAP		0x208A
struct hci_cp_le_cs_rd_local_supp_cap {
	__le16	handle;
} __packed;

#define HCI_OP_LE_CS_WR_CACHED_RMT_SUPP_CAP	0x208B
struct hci_cp_le_cs_wr_cached_rmt_supp_cap {
	__le16	handle;
	__u8	num_config_supported;
	__le16	max_consecutive_procedures_supported;
	__u8	num_antennas_supported;
	__u8	max_antenna_paths_supported;
	__u8	roles_supported;
	__u8	modes_supported;
	__u8	rtt_capability;
	__u8	rtt_aa_only_n;
	__u8	rtt_sounding_n;
	__u8	rtt_random_payload_n;
	__le16	nadm_sounding_capability;
	__le16	nadm_random_capability;
	__u8	cs_sync_phys_supported;
	__le16	subfeatures_supported;
	__le16	t_ip1_times_supported;
	__le16	t_ip2_times_supported;
	__le16	t_fcs_times_supported;
	__le16	t_pm_times_supported;
	__u8	t_sw_time_supported;
	__u8	tx_snr_capability;
} __packed;

struct hci_rp_le_cs_wr_cached_rmt_supp_cap {
	__u8	status;
	__le16	handle;
} __packed;

#define HCI_OP_LE_CS_SEC_ENABLE			0x208C
struct hci_cp_le_cs_sec_enable {
	__le16	handle;
} __packed;

#define HCI_OP_LE_CS_SET_DEFAULT_SETTINGS	0x208D
struct hci_cp_le_cs_set_default_settings {
	__le16	handle;
	__u8	role_enable;
	__u8	cs_sync_ant_sel;
	__s8	max_tx_power;
} __packed;

struct hci_rp_le_cs_set_default_settings {
	__u8	status;
	__le16	handle;
} __packed;

#define HCI_OP_LE_CS_RD_RMT_FAE_TABLE		0x208E
struct hci_cp_le_cs_rd_rmt_fae_table {
	__le16	handle;
} __packed;

#define HCI_OP_LE_CS_WR_CACHED_RMT_FAE_TABLE	0x208F
struct hci_cp_le_cs_wr_rmt_cached_fae_table {
	__le16	handle;
	__u8	remote_fae_table[72];
} __packed;

struct hci_rp_le_cs_wr_rmt_cached_fae_table {
	__u8	status;
	__le16	handle;
} __packed;

#define HCI_OP_LE_CS_CREATE_CONFIG		0x2090
struct hci_cp_le_cs_create_config {
	__le16	handle;
	__u8	config_id;
	__u8	create_context;
	__u8	main_mode_type;
	__u8	sub_mode_type;
	__u8	min_main_mode_steps;
	__u8	max_main_mode_steps;
	__u8	main_mode_repetition;
	__u8	mode_0_steps;
	__u8	role;
	__u8	rtt_type;
	__u8	cs_sync_phy;
	__u8	channel_map[10];
	__u8	channel_map_repetition;
	__u8	channel_selection_type;
	__u8	ch3c_shape;
	__u8	ch3c_jump;
	__u8	reserved;
} __packed;

#define HCI_OP_LE_CS_REMOVE_CONFIG		0x2091
struct hci_cp_le_cs_remove_config {
	__le16	handle;
	__u8	config_id;
} __packed;

#define HCI_OP_LE_CS_SET_CH_CLASSIFICATION	0x2092
struct hci_cp_le_cs_set_ch_classification {
	__u8	ch_classification[10];
} __packed;

struct hci_rp_le_cs_set_ch_classification {
	__u8	status;
} __packed;

#define HCI_OP_LE_CS_SET_PROC_PARAM		0x2093
struct hci_cp_le_cs_set_proc_param {
	__le16	handle;
	__u8	config_id;
	__le16	max_procedure_len;
	__le16	min_procedure_interval;
	__le16	max_procedure_interval;
	__le16	max_procedure_count;
	__u8	min_subevent_len[3];
	__u8	max_subevent_len[3];
	__u8	tone_antenna_config_selection;
	__u8	phy;
	__u8	tx_power_delta;
	__u8	preferred_peer_antenna;
	__u8	snr_control_initiator;
	__u8	snr_control_reflector;
} __packed;

struct hci_rp_le_cs_set_proc_param {
	__u8	status;
	__le16	handle;
} __packed;

#define HCI_OP_LE_CS_SET_PROC_ENABLE		0x2094
struct hci_cp_le_cs_set_proc_enable {
	__le16	handle;
	__u8	config_id;
	__u8	enable;
} __packed;

#define HCI_OP_LE_CS_TEST			0x2095
struct hci_cp_le_cs_test {
	__u8	main_mode_type;
	__u8	sub_mode_type;
	__u8	main_mode_repetition;
	__u8	mode_0_steps;
	__u8	role;
	__u8	rtt_type;
	__u8	cs_sync_phy;
	__u8	cs_sync_antenna_selection;
	__u8	subevent_len[3];
	__le16	subevent_interval;
	__u8	max_num_subevents;
	__u8	transmit_power_level;
	__u8	t_ip1_time;
	__u8	t_ip2_time;
	__u8	t_fcs_time;
	__u8	t_pm_time;
	__u8	t_sw_time;
	__u8	tone_antenna_config_selection;
	__u8	reserved;
	__u8	snr_control_initiator;
	__u8	snr_control_reflector;
	__le16	drbg_nonce;
	__u8	channel_map_repetition;
	__le16	override_config;
	__u8	override_parameters_length;
	__u8	override_parameters_data[];
} __packed;

struct hci_rp_le_cs_test {
	__u8	status;
} __packed;

#define HCI_OP_LE_CS_TEST_END			0x2096

#define HCI_OP_LE_SET_HOST_FEATURE_V2		0x2097
struct hci_cp_le_set_host_feature_v2 {
	__le16	bit_number;
	__u8	bit_value;
} __packed;

#define HCI_OP_LE_CONN_RATE			0x20a1
struct hci_cp_le_conn_rate {
	__le16	handle;
	__le16	interval_min;
	__le16	interval_max;
	__le16	subrate_min;
	__le16	subrate_max;
	__le16	max_latency;
	__le16	cont_num;
	__le16	supv_timeout;
	__le16	min_ce_len;
	__le16	max_ce_len;
} __packed;

#define HCI_OP_LE_SET_DEF_RATE			0x20a2
struct hci_cp_le_set_def_rate {
	__le16	interval_min;
	__le16	interval_max;
	__le16	subrate_min;
	__le16	subrate_max;
	__le16	max_latency;
	__le16	cont_num;
	__le16	supv_timeout;
	__le16	min_ce_len;
	__le16	max_ce_len;
} __packed;

#define HCI_OP_LE_READ_CONN_INTERVAL		0x20a3
struct hci_le_conn_interval_group {
	__le16	min;
	__le16	max;
	__le16	stride;
} __packed;

struct hci_cmd_sync_work_entry {
	struct list_head list;
	hci_cmd_sync_work_func_t func;
	void *data;
	hci_cmd_sync_work_destroy_t destroy;
};

struct hci_ops {
	int (*scan_start)(struct hci_dev *hci_dev, bool active);
	int (*scan_stop)(struct hci_dev *hci_dev);
	int (*connect)(struct hci_dev *hci_dev, const bdaddr_t *addr, u8 type);
	int (*disconnect)(struct hci_dev *hci_dev, u16 handle);
	int (*advertise_start)(struct hci_dev *hci_dev);
	int (*advertise_stop)(struct hci_dev *hci_dev);
	int (*send_acl)(struct hci_dev *hci_dev, u16 handle, const void *data, size_t len);
};

struct le_scan_params {
	u8 type;
	__le16 interval;
	__le16 window;
	u8 own_addr_type;
	u8 filter_policy;
} __packed;

struct le_scan_enable {
	u8 enable;
	u8 filter_duplicates;
} __packed;

struct le_ext_scan_params {
	u8 own_addr_type;
	u8 filter_policy;
	u8 scanning_phys;
	u8 type;
	__le16 interval;
	__le16 window;
} __packed;

struct le_ext_scan_enable {
	u8 enable;
	u8 filter_duplicates;
	__le16 duration;
	__le16 period;
} __packed;

static int hci_runtime_init(struct module_controller *controller){
	int ret = 0;

	if(controller == NULL || controller->hci_state_initialized == true){
		return ret;
	}
	ret = pthread_mutex_init(&controller->hci_state_lock, NULL);
	if(ret != 0){
		return -ret;
	}
	ret = pthread_cond_init(&controller->hci_state_cond, NULL);
	if(ret != 0){
		pthread_mutex_destroy(&controller->hci_state_lock);
		return -ret;
	}
	ret = pthread_mutex_init(&controller->hci_raw_lock, NULL);
	if(ret != 0){
		pthread_cond_destroy(&controller->hci_state_cond);
		pthread_mutex_destroy(&controller->hci_state_lock);
		return -ret;
	}
	ret = pthread_cond_init(&controller->hci_raw_cond, NULL);
	if(ret != 0){
		pthread_mutex_destroy(&controller->hci_raw_lock);
		pthread_cond_destroy(&controller->hci_state_cond);
		pthread_mutex_destroy(&controller->hci_state_lock);
		return -ret;
	}
	ret = pthread_mutex_init(&controller->bit_wait_lock, NULL);
	if(ret != 0){
		pthread_cond_destroy(&controller->hci_raw_cond);
		pthread_mutex_destroy(&controller->hci_raw_lock);
		pthread_cond_destroy(&controller->hci_state_cond);
		pthread_mutex_destroy(&controller->hci_state_lock);
		return -ret;
	}
	ret = pthread_cond_init(&controller->bit_wait_cond, NULL);
	if(ret != 0){
		pthread_mutex_destroy(&controller->bit_wait_lock);
		pthread_cond_destroy(&controller->hci_raw_cond);
		pthread_mutex_destroy(&controller->hci_raw_lock);
		pthread_cond_destroy(&controller->hci_state_cond);
		pthread_mutex_destroy(&controller->hci_state_lock);
		return -ret;
	}
	INIT_LIST_HEAD(&controller->hci_dev_list);
	INIT_LIST_HEAD(&controller->hci_cb_list);
	controller->hci_dev = NULL;
	controller->hci_stopping = false;
	controller->hci_setup_complete = false;
	controller->hci_setup_status = -EINPROGRESS;
	controller->hci_state_initialized = true;
	controller->hci_raw_initialized = true;
	return ret;
}

static void hci_runtime_destroy(struct module_controller *controller){
	int ret = 0;

	if(controller == NULL || controller->hci_state_initialized == false){
		return;
	}
	pthread_cond_destroy(&controller->bit_wait_cond);
	pthread_mutex_destroy(&controller->bit_wait_lock);
	pthread_cond_destroy(&controller->hci_raw_cond);
	pthread_mutex_destroy(&controller->hci_raw_lock);
	pthread_cond_destroy(&controller->hci_state_cond);
	pthread_mutex_destroy(&controller->hci_state_lock);
	controller->hci_raw_initialized = false;
	controller->hci_state_initialized = false;
}

static void hci_publish_state(struct hci_dev *hci_dev, int status){
	int ret = 0;

	if(director.hci_state_initialized == false){
		return;
	}
	pthread_mutex_lock(&director.hci_state_lock);
	director.hci_dev = hci_dev;
	director.hci_setup_status = status;
	director.hci_setup_complete = true;
	pthread_cond_broadcast(&director.hci_state_cond);
	pthread_mutex_unlock(&director.hci_state_lock);
}

static int hci_wait_ready(unsigned int timeout_ms){
	int ret = 0;
	struct timespec timeout = {};

	if(director.hci_state_initialized == false){
		return -ENODEV;
	}
	clock_gettime(CLOCK_REALTIME, &timeout);
	timeout.tv_sec += timeout_ms / 1000;
	timeout.tv_nsec += (timeout_ms % 1000) * 1000000ULL;
	if(timeout.tv_nsec >= NSEC_PER_SEC){
		timeout.tv_sec++;
		timeout.tv_nsec -= NSEC_PER_SEC;
	}
	pthread_mutex_lock(&director.hci_state_lock);
	while(director.hci_setup_complete == false && director.hci_stopping == false){
		ret = pthread_cond_timedwait(&director.hci_state_cond, &director.hci_state_lock, &timeout);
		if(ret == ETIMEDOUT){
			pthread_mutex_unlock(&director.hci_state_lock);
			return -ETIMEDOUT;
		}
	}
	ret = director.hci_setup_status;
	pthread_mutex_unlock(&director.hci_state_lock);
	return ret;
}

static inline struct hci_devcoredump *hci_devcd(struct hci_dev *hci_dev){
	return (struct hci_devcoredump *)&hci_dev->dump;
}

static inline bool hci_devcd_enabled(struct hci_dev *hci_dev){
	return hci_dev != NULL && hci_devcd(hci_dev)->supported;
}

static void hci_devcd_reset(struct hci_dev *hci_dev){
	struct hci_devcoredump *dump = NULL;

	if (hci_dev == NULL){
		return;
	}

	dump = hci_devcd(hci_dev);
	free(dump->head);
	dump->head = NULL;
	dump->tail = NULL;
	dump->end = NULL;
	dump->alloc_size = 0;
	dump->state = HCI_DEVCOREDUMP_IDLE;
	skb_queue_purge(&dump->dump_q);
}

static bool hci_devcd_copy(struct hci_dev *hci_dev, const void *data, int len){
	struct hci_devcoredump *dump = hci_devcd(hci_dev);

	if (data == NULL || dump->tail == NULL || len > (int)(dump->end - dump->tail)){
		return false;
	}

	memcpy(dump->tail, data, len);
	dump->tail += len;
	return true;
}

static void hci_devcd_notify(struct hci_dev *hci_dev, int state){
	struct hci_devcoredump *dump = hci_devcd(hci_dev);

	if (dump->notify_change != NULL){
		dump->notify_change(hci_dev, state);
	}
}

static void hci_devcd_rx(struct work_struct *work){
	int ret = 0;
	int old_state = 0;
	u32 dump_size = 0;
	struct sk_buff *skb = NULL;
	struct hci_dev *hci_dev = NULL;
	struct hci_devcoredump *dump = NULL;
	struct hci_devcoredump_skb_cb *cb = NULL;
	struct hci_devcoredump_skb_pattern *pattern = NULL;

	hci_dev = director.hci_dev;
	if (hci_dev == NULL){
		return;
	}
	dump = hci_devcd(hci_dev);
	if(&dump->dump_rx != work){
		return;
	}

	while ((skb = skb_dequeue(&dump->dump_q)) != NULL){
		cb = (struct hci_devcoredump_skb_cb *)skb->cb;
		old_state = dump->state;

		switch (cb->pkt_type) {
		case HCI_DEVCOREDUMP_PKT_INIT:
			if (dump->state != HCI_DEVCOREDUMP_IDLE || skb->len != sizeof(dump_size)){
				break;
			}
			dump_size = get_unaligned_le32(skb->data);
			if (dump_size == 0){
				break;
			}
			dump->head = calloc(1, dump_size);
			if (dump->head == NULL){
				break;
			}
			dump->alloc_size = dump_size;
			dump->tail = dump->head;
			dump->end = dump->head + dump_size;
			dump->state = HCI_DEVCOREDUMP_ACTIVE;
			break;
		case HCI_DEVCOREDUMP_PKT_SKB:
			if (dump->state == HCI_DEVCOREDUMP_ACTIVE){
				hci_devcd_copy(hci_dev, skb->data, skb->len);
			}
			break;
		case HCI_DEVCOREDUMP_PKT_PATTERN:
			if (dump->state != HCI_DEVCOREDUMP_ACTIVE || skb->len != sizeof(*pattern)){
				break;
			}
			pattern = (struct hci_devcoredump_skb_pattern *)skb->data;
			if (pattern->len <= (int)(dump->end - dump->tail)){
				memset(dump->tail, pattern->pattern, pattern->len);
				dump->tail += pattern->len;
			}
			break;
		case HCI_DEVCOREDUMP_PKT_COMPLETE:
			if (dump->state == HCI_DEVCOREDUMP_ACTIVE){
				dump->state = HCI_DEVCOREDUMP_DONE;
			}
			break;
		case HCI_DEVCOREDUMP_PKT_ABORT:
			if (dump->state == HCI_DEVCOREDUMP_ACTIVE){
				dump->state = HCI_DEVCOREDUMP_ABORT;
			}
			break;
		default:
			break;
		}

		kfree_skb(skb);
		if (old_state != dump->state){
			hci_devcd_notify(hci_dev, dump->state);
		}
		if (dump->state == HCI_DEVCOREDUMP_DONE || dump->state == HCI_DEVCOREDUMP_ABORT){
			hci_devcd_reset(hci_dev);
		}
	}
}

static void hci_devcd_setup(struct hci_dev *hci_dev){
	struct work_struct *work = NULL;
	struct hci_devcoredump *dump = NULL;

	dump = hci_devcd(hci_dev);
	work = &dump->dump_rx;
	atomic_store(&work->data, 0);
	INIT_LIST_HEAD(&work->entry);
	work->func = hci_devcd_rx;
	skb_queue_head_init(&dump->dump_q);
	dump->state = HCI_DEVCOREDUMP_IDLE;
}

static int hci_devcd_queue(struct hci_dev *hci_dev, struct sk_buff *skb){
	int ret = 0;
	struct hci_devcoredump *dump = NULL;

	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	if (hci_devcd_enabled(hci_dev) == false){
		kfree_skb(skb);
		ret = -EOPNOTSUPP;
		return ret;
	}
	dump = hci_devcd(hci_dev);
	skb_queue_tail(&dump->dump_q, skb);
	queue_work(hci_dev->workqueue, &dump->dump_rx);
	return ret;
}

/* hci_devcd_shutdown: deinitialize the hci coredump part */
static void hci_devcd_shutdown(struct hci_dev *hci_dev){
	struct hci_devcoredump *dump = NULL;

	if (hci_dev == NULL){
		return;
	}
	dump = hci_devcd(hci_dev);
	dump->supported = false;
	cancel_work_sync(&dump->dump_rx);
	hci_devcd_reset(hci_dev);
}

static inline struct hci_event_hdr *hci_event_hdr(const struct sk_buff *skb){
	return (struct hci_event_hdr *) skb->data;
}

static inline struct hci_acl_hdr *hci_acl_hdr(const struct sk_buff *skb){
	return (struct hci_acl_hdr *) skb->data;
}

static inline struct hci_sco_hdr *hci_sco_hdr(const struct sk_buff *skb){
	return (struct hci_sco_hdr *) skb->data;
}

static inline struct hci_iso_hdr *hci_iso_hdr(const struct sk_buff *skb){
	return (struct hci_iso_hdr *)skb->data;
}

/* hci_cmd_data: get data from the previously sent command */
static void *hci_cmd_data(struct sk_buff *skb, __u16 opcode){
	struct hci_command_hdr *hdr = NULL;

	if (skb == NULL || skb->len < HCI_COMMAND_HDR_SIZE){
		return NULL;
	}

	hdr = (void *)skb->data;

	if (hdr->opcode != cpu_to_le16(opcode)){
		return NULL;
	}
	return skb->data + HCI_COMMAND_HDR_SIZE;
}

/* hci_sent_cmd_data: get data from the previously sent command */
static void *hci_sent_cmd_data(struct hci_dev *hci_dev, __u16 opcode){
	void *data = NULL;

	/* Check if opcode matches last sent command */
	data = hci_cmd_data(hci_dev->sent_cmd, opcode);
	if (data == NULL){
		/* Check if opcode matches last request */
		data = hci_cmd_data(hci_dev->req_skb, opcode);
	}
	return data;
}

static void hci_deliver_raw(struct hci_dev *hci_dev, struct sk_buff *skb){
	int ret = 0;
	struct sk_buff *old = NULL;

	if(hci_dev == NULL || skb == NULL){
		kfree_skb(skb);
		return;
	}
	if(director.hci_raw_initialized == false || director.hci_stopping == true){
		kfree_skb(skb);
		return;
	}
	pthread_mutex_lock(&director.hci_raw_lock);
	while(skb_queue_len(&hci_dev->raw_q) >= HCI_RAW_QUEUE_MAX){
		old = skb_dequeue(&hci_dev->raw_q);
		kfree_skb(old);
	}
	skb_queue_tail(&hci_dev->raw_q, skb);
	pthread_cond_broadcast(&director.hci_raw_cond);
	pthread_mutex_unlock(&director.hci_raw_lock);
}

static void hci_adv_name(const u8 *data, u8 len, char *name, size_t size){
	u8 field = 0;
	u8 name_len = 0;
	const u8 *value = NULL;

	for(u8 i = 0; i < len && data[i] != 0; i += field + 1){
		field = data[i];
		if(field < 1 || i + field >= len){
			break;
		}
		if(data[i + 1] == 0x09 || (data[i + 1] == 0x08 && value == NULL)){
			value = data + i + 2;
			name_len = field - 1;
			if(data[i + 1] == 0x09){
				break;
			}
		}
	}
	if(value == NULL){
		strcpy(name, "<unknown>");
		return;
	}
	if(name_len >= size){
		name_len = size - 1;
	}
	for(u8 i = 0; i < name_len; i++){
		name[i] = value[i] >= 0x20 && value[i] <= 0x7e ? value[i] : '.';
	}
	name[name_len] = '\0';
}

/* hci_print_le_scan_result: output the response from the bluetooth fw for a scan request */
static int hci_print_le_scan_result(struct sk_buff *skb){
	int ret = 0;
	u8 len = 0;
	u8 reports = 0;
	u8 *p = NULL;
	u8 *end = NULL;
	char name[256] = {};

	if(skb == NULL || skb->len < 4 || skb->data[0] != 0x3e){
		ret = -EINVAL;
		return ret;
	}
	p = skb->data + 2;
	end = p + skb->data[1];
	if(p + 2 > end){
		ret = -EINVAL;
		return ret;
	}
	reports = p[1];
	p += 2;
	/* parse the actual scan records */
	for(u8 i = 0; i < reports; i++){
		if(skb->data[2] == 0x02){
			if(p + 10 > end){
				return ret;
			}
			len = p[8];
			if(p + 10 + len > end){
				return ret;
			}
			hci_adv_name(p + 9, len, name, sizeof(name));
			/* if debugging is enabled, print also the bluetooth device name */
			#ifdef ENABLE_DBG_PRINT
			printf("[*] bt scan: %02x:%02x:%02x:%02x:%02x:%02x type=%u rssi=%d name=%s\n", p[7], p[6], p[5], p[4], p[3], p[2], p[1], (s8)p[9 + len], name);
			#else
			printf("[*] bt scan: %02x:%02x:%02x:%02x:%02x:%02x rssi=%d name=%s\n", p[7], p[6], p[5], p[4], p[3], p[2], (s8)p[9 + len], name);
			#endif
			p += 10 + len;
		}else if(skb->data[2] == 0x0d){
			if(p + 24 > end){
				return ret;
			}
			len = p[23];
			if(p + 24 + len > end){
				return ret;
			}
			hci_adv_name(p + 24, len, name, sizeof(name));
			/* if debugging is enabled, print also the bluetooth device name */
			#ifdef ENABLE_DBG_PRINT
			printf("[*] bt scan: %02x:%02x:%02x:%02x:%02x:%02x type=%u rssi=%d name=%s\n", p[8], p[7], p[6], p[5], p[4], p[3], p[2], (s8)p[13], name);
			#else
			printf("[*] bt scan: %02x:%02x:%02x:%02x:%02x:%02x rssi=%d name=%s\n", p[8], p[7], p[6], p[5], p[4], p[3], (s8)p[13], name);
			#endif
			p += 24 + len;
		}else{
			return ret;
		}
	}
	return ret;
}

static int hci_print_classic_scan_result(struct sk_buff *skb){
	int ret = 0;
	u8 event = 0;
	u8 reports = 0;
	u8 record_len = 0;
	u8 *p = NULL;
	u8 *end = NULL;

	if(skb == NULL || skb->len < 3){
		ret = -EINVAL;
		return ret;
	}
	event = skb->data[0];
	p = skb->data + 2;
	end = p + skb->data[1];
	if(end > skb->data + skb->len){
		ret = -EINVAL;
		return ret;
	}
	reports = *p++;
	record_len = event == 0x2f ? 254 : 14;
	for(u8 i = 0; i < reports; i++){
		if(p + record_len > end){
			ret = -EINVAL;
			return ret;
		}
		/* maintain this as the default */
		printf("[*] bt scan: %02x:%02x:%02x:%02x:%02x:%02x", p[5], p[4], p[3], p[2], p[1], p[0]);
		if(event == 0x22 || event == 0x2f){
			printf(" rssi=%d", (s8)p[13]);
		}
		printf("\n");
		p += record_len;
	}
	return ret;
}

/* hci_add_acl_hdr: create the acl header */
static void hci_add_acl_hdr(struct sk_buff *skb, __u16 handle, __u16 flags){
	int len = 0;
	struct hci_acl_hdr *hdr = NULL;

	len = skb->len;
	skb_push(skb, HCI_ACL_HDR_SIZE);
	skb_reset_transport_header(skb);
	hdr = (struct hci_acl_hdr *)skb_transport_header(skb);
	hdr->handle = cpu_to_le16(hci_handle_pack(handle, flags));
	hdr->dlen = cpu_to_le16(len);
}

static u8 hci_dev_classify_pkt_type(struct hci_dev *hci_dev, struct sk_buff *skb){
	struct bt_skb_cb *cb = NULL;
	u8 (*classify_pkt_type)(struct hci_dev *hci_dev, struct sk_buff *skb) = NULL;

	if (hci_dev->classify_pkt_type != NULL){
		classify_pkt_type = hci_dev->classify_pkt_type;
		return classify_pkt_type(hci_dev, skb);
	}
	cb = (struct bt_skb_cb *)skb->cb;
	return cb->pkt_type;
}

static inline void hci_cpu_to_le24(__u32 val, __u8 dst[3]){
	dst[0] = val & 0xff;
	dst[1] = (val & 0xff00) >> 8;
	dst[2] = (val & 0xff0000) >> 16;
}

static inline unsigned int hci_conn_num(struct hci_dev *hci_dev, __u8 type){
	int ret = 0;
	struct hci_conn_hash *h = NULL;

	h = &hci_dev->conn_hash;
	switch (type) {
		case ACL_LINK:
			ret = h->acl_num;
			return ret;
		case LE_LINK:
			ret = h->le_num;
			return ret;
		case SCO_LINK:
		case ESCO_LINK:
			ret = h->sco_num;
			return ret;
		case CIS_LINK:
			ret = h->cis_num;
			return ret;
		case BIS_LINK:
			ret = h->bis_num;
			return ret;
		case PA_LINK:
			ret = h->pa_num;
			return ret;
		default:
			return ret;
	}
}

static inline __u8 hci_conn_lookup_type(struct hci_dev *hci_dev, __u16 handle){
	__u8 type = INVALID_LINK;
	struct hci_conn_hash *h = NULL;
	struct hci_conn *hci_conn = NULL;

	h = &hci_dev->conn_hash;
	// TODO
	#if 0
	list_for_each_entry_rcu(hci_conn, &h->list, list) {
		if (hci_conn->handle == handle) {
			type = hci_conn->type;
			break;
		}
	}
	#endif
	return type;
}

static inline unsigned int hci_conn_count(struct hci_dev *hci_dev){
	struct hci_conn_hash *c = NULL;

	c = &hci_dev->conn_hash;
	return c->acl_num + c->sco_num + c->le_num + c->cis_num + c->bis_num + c->pa_num;
}

static inline unsigned int hci_iso_count(struct hci_dev *hci_dev){
	struct hci_conn_hash *c = NULL;

	c = &hci_dev->conn_hash;
	return c->cis_num + c->bis_num;
}

static inline struct sk_buff *bt_skb_alloc(unsigned int len, int how){
	struct sk_buff *skb = NULL;

	skb = alloc_skb(len + BT_SKB_RESERVE, how);
	if (skb != NULL){
		skb_reserve(skb, BT_SKB_RESERVE);
	}
	return skb;
}

static void hci_request_init(struct hci_request *req, struct hci_dev *hci_dev){
	skb_queue_head_init(&req->cmd_q);
	req->hci_dev = hci_dev;
	req->err = 0;
}

static inline void discovery_init(struct hci_dev *hci_dev){
	struct discovery_state *discovery = NULL;

	discovery = &hci_dev->discovery;
	discovery->state = DISCOVERY_STOPPED;
	INIT_LIST_HEAD(&discovery->all);
	INIT_LIST_HEAD(&discovery->unknown);
	INIT_LIST_HEAD(&discovery->resolve);
	discovery->report_invalid_rssi = true;
	discovery->rssi = HCI_RSSI_INVALID;
}

static inline void hci_discovery_filter_clear(struct hci_dev *hci_dev){
	struct discovery_state *discovery = NULL;

	discovery = &hci_dev->discovery;
	discovery->result_filtering = false;
	discovery->report_invalid_rssi = true;
	discovery->rssi = HCI_RSSI_INVALID;
	discovery->uuid_count = 0;

	kfree(discovery->uuids);
	discovery->uuids = NULL;
}

static struct sk_buff *hci_cmd_sync_alloc(struct hci_dev *hci_dev, u16 opcode, u32 plen, const void *param, struct sock *sk){
	int len = 0;
	struct sk_buff *skb = NULL;
	struct bt_skb_cb *cb = NULL;
	struct hci_command_hdr *hdr = NULL;

	len = HCI_COMMAND_HDR_SIZE + plen;
	skb = bt_skb_alloc(len, GFP_ATOMIC);
	if (skb == NULL){
		return NULL;
	}
	hdr = skb_put(skb, HCI_COMMAND_HDR_SIZE);
	hdr->opcode = cpu_to_le16(opcode);
	hdr->plen = plen;

	if (plen){
		skb_put_data(skb, param, plen);
	}
	cb = (struct bt_skb_cb *)skb->cb;
	cb->pkt_type = HCI_COMMAND_PKT;
	cb->hci.opcode = opcode;
	if(sk != NULL){
		cb->hci.sk = sk;
		refcount_inc(&sk->sk_refcnt);
	}
	return skb;
}

static void hci_cmd_sync_work(struct work_struct *work){
	int ret = 0;
	struct hci_dev *hci_dev = NULL;
	struct hci_cmd_sync_work_entry *entry = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		return;
	}
	while(true){
		mutex_lock(&hci_dev->cmd_sync_work_lock);
		if(list_empty(&hci_dev->cmd_sync_work_list)){
			mutex_unlock(&hci_dev->cmd_sync_work_lock);
			break;
		}
		entry = list_first_entry(&hci_dev->cmd_sync_work_list, struct hci_cmd_sync_work_entry, list);
		list_del_init(&entry->list);
		mutex_unlock(&hci_dev->cmd_sync_work_lock);
		ret = entry->func == NULL ? -EINVAL : entry->func(hci_dev, entry->data);
		if(entry->destroy != NULL){
			entry->destroy(hci_dev, entry->data, ret);
		}
		free(entry);
	}
}

/* hci_send_frame: final function at the hci level which calls 'hci_send' and invoke the USB dongle vendor function for sending the frame (encapsulated through sk_buff) */
static int hci_send_frame(struct hci_dev *hci_dev, struct sk_buff *skb){
	int ret = 0;
	struct bt_skb_cb *bt_skb_cb = NULL;
	int (*hci_send)(struct hci_dev *hci_dev, struct sk_buff *skb) = NULL;

	bt_skb_cb = (struct bt_skb_cb *)skb->cb;
	hci_send = hci_dev->send;
	/* Time stamp */
	__net_timestamp(skb);

	/* decide if enable a monitor-mode like function here or not. */
	#if 0
	/* Send copy to monitor */
	hci_send_to_monitor(hci_dev, skb);
	if (atomic_load(&hci_dev->promisc)) {
		hci_send_to_sock(hci_dev, skb);
	}
	#endif

	skb_orphan(skb);
	if (!test_bit(HCI_RUNNING, &hci_dev->flags)) {
		printf("[!] hci_send_frame: HCI device is not running\n");
		kfree_skb(skb);
		ret = -EINVAL;
		return ret;
	}
	if (bt_skb_cb->pkt_type == HCI_DRV_PKT) {
		/* Intercept HCI driver packet here and don't go with hci_dev->send callback */
		ret = hci_drv_process_cmd(hci_dev, skb);
		kfree_skb(skb);
		return ret;
	}

	ret = hci_send(hci_dev, skb);
	if (ret < 0) {
		kfree_skb(skb);
		return ret;
	}
	return ret;
}

static void hci_cmd_sync_add(struct hci_request *req, u16 opcode, u32 plen, const void *param, u8 event, struct sock *sk){
	struct sk_buff *skb = NULL;
	struct hci_dev *hci_dev = NULL;
	struct bt_skb_cb *bt_skb_cb = NULL;

	hci_dev = req->hci_dev;
	if (req->err){
		return;
	}
	skb = hci_cmd_sync_alloc(hci_dev, opcode, plen, param, sk);
	if (skb == NULL) {
		#ifdef ENABLE_DBG_PRINT
		printf("[!] hci_dev: no memory for command (opcode 0x%4.4x)", opcode);
		#endif
		req->err = -ENOMEM;
		return;
	}
	bt_skb_cb = (struct bt_skb_cb *)skb->cb;
	if (skb_queue_empty(&req->cmd_q)){
		bt_skb_cb->hci.req_flags |= HCI_REQ_START;
	}
	bt_skb_cb->hci.req_event = event;
	skb_queue_tail(&req->cmd_q, skb);
}

static void hci_cmd_sync_complete(struct hci_dev *hci_dev, u8 result, u16 opcode, struct sk_buff *skb){
	int ret = 0;
	struct sock *sk = NULL;
	struct sk_buff *request = NULL;
	struct bt_skb_cb *request_cb = NULL;

	if(hci_dev == NULL || hci_dev->req_status != HCI_REQ_PEND){
		return;
	}
	request = hci_dev->req_skb;
	if(request != NULL){
		request_cb = (struct bt_skb_cb *)request->cb;
		sk = request_cb->hci.sk;
		request_cb->hci.sk = NULL;
	}
	hci_dev->req_result = result;
	hci_dev->req_status = HCI_REQ_DONE;
	kfree_skb(hci_dev->req_skb);
	hci_dev->req_skb = NULL;
	if(sk != NULL){
		sock_put(sk);
	}
	if(skb != NULL){
		hci_dev->req_rsp = skb_get(skb);
	}
	wake_up_interruptible(&hci_dev->req_wait_q);
}

static void hci_drop_request(struct hci_dev *hci_dev){
	int ret = 0;
	struct sk_buff *request = NULL;
	struct bt_skb_cb *cb = NULL;

	if(hci_dev == NULL){
		return;
	}
	request = hci_dev->req_skb;
	if(request == NULL){
		return;
	}
	cb = (struct bt_skb_cb *)request->cb;
	if(cb->hci.sk != NULL){
		sock_put(cb->hci.sk);
		cb->hci.sk = NULL;
	}
	kfree_skb(hci_dev->req_skb);
	hci_dev->req_skb = NULL;
}

static int hci_req_sync_run(struct hci_request *req){
	int ret = 0;
	struct sk_buff *skb = NULL;
	struct hci_dev *hci_dev = NULL;
	struct bt_skb_cb *bt_skb_cb = NULL;

	hci_dev = req->hci_dev;
	/* If an error occurred during request building, remove all HCI
	 * commands queued on the HCI request queue.
	 */
	if (req->err) {
		skb_queue_purge(&req->cmd_q);
		ret = req->err;
		return ret;
	}

	/* Do not allow empty requests */
	ret = skb_queue_empty(&req->cmd_q);
	if(ret){
		ret = -ENODATA;
		return ret;
	}
	skb = skb_peek_tail(&req->cmd_q);
	bt_skb_cb = skb->cb;
	bt_skb_cb->hci.req_complete_skb = hci_cmd_sync_complete;
	bt_skb_cb->hci.req_flags |= HCI_REQ_SKB;
	skb_queue_splice_tail(&req->cmd_q, &hci_dev->cmd_q);
	queue_work(hci_dev->workqueue, &hci_dev->cmd_work);
	return ret;
}

static struct hci_cmd_sync_work_entry *_hci_cmd_sync_lookup_entry(struct hci_dev *hci_dev, hci_cmd_sync_work_func_t func, void *data, hci_cmd_sync_work_destroy_t destroy){
	struct hci_cmd_sync_work_entry *tmp = NULL;
	struct hci_cmd_sync_work_entry *entry = NULL;

	list_for_each_entry_safe(entry, tmp, &hci_dev->cmd_sync_work_list, list) {
		if (func && entry->func != func){
			continue;
		}
		if (data && entry->data != data){
			continue;
		}
		if (destroy && entry->destroy != destroy){
			continue;
		}
		return entry;
	}
	return NULL;
}

/* hci_rx_work: workqueue used for getting the incoming HCI message from the firmware */
static void hci_rx_work(struct work_struct *work){
	int ret = 0;
	bool matched = false;
	u8 event = 0;
	u8 status = 0;
	u8 ncmd = 0;
	u16 opcode = 0;
	struct sk_buff *skb = NULL;
	struct hci_dev *hci_dev = NULL;
	struct sk_buff *request = NULL;
	struct bt_skb_cb *packet_cb = NULL;
	struct bt_skb_cb *request_cb = NULL;
	hci_req_complete_t complete = NULL;
	hci_req_complete_skb_t complete_skb = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		return;
	}
	while((skb = skb_dequeue(&hci_dev->rx_q)) != NULL){
		packet_cb = (struct bt_skb_cb *)skb->cb;
		if(packet_cb->pkt_type == HCI_DRV_PKT){
			ret = hci_drv_process_cmd(hci_dev, skb);
			kfree_skb(skb);
			continue;
		}
		if(packet_cb->pkt_type != HCI_EVENT_PKT){
			hci_deliver_raw(hci_dev, skb);
			continue;
		}
		if(skb->len < HCI_EVENT_HDR_SIZE || skb->len < HCI_EVENT_HDR_SIZE + skb->data[1]){
			kfree_skb(skb);
			continue;
		}
		event = skb->data[0];
		request = hci_dev->req_skb;
		request_cb = request == NULL ? NULL : (struct bt_skb_cb *)request->cb;
		status = 0;
		opcode = 0;
		matched = false;
		if(event == 0x0e){
			if(skb->len < 5){
				kfree_skb(skb);
				continue;
			}
			ncmd = skb->data[2];
			opcode = get_unaligned_le16(skb->data + 3);
			if(skb->len > 5){
				status = skb->data[5];
			}
			atomic_store(&hci_dev->cmd_cnt, ncmd);
			if(ncmd != 0 && !skb_queue_empty(&hci_dev->cmd_q)){
				queue_work(hci_dev->workqueue, &hci_dev->cmd_work);
			}
			if(request_cb != NULL && request_cb->hci.opcode == opcode && request_cb->hci.req_event == 0){
				skb_pull(skb, 5);
				matched = true;
			}
		}else if(event == 0x0f){
			if(skb->len < 6){
				kfree_skb(skb);
				continue;
			}
			status = skb->data[2];
			ncmd = skb->data[3];
			opcode = get_unaligned_le16(skb->data + 4);
			atomic_store(&hci_dev->cmd_cnt, ncmd);
			if(ncmd != 0 && !skb_queue_empty(&hci_dev->cmd_q)){
				queue_work(hci_dev->workqueue, &hci_dev->cmd_work);
			}
			if(request_cb != NULL && request_cb->hci.opcode == opcode && (status != 0 || request_cb->hci.req_event == 0)){
				skb_pull(skb, 6);
				matched = true;
			}
		}else if(request_cb != NULL && request_cb->hci.req_event == event){
			opcode = request_cb->hci.opcode;
			skb_pull(skb, HCI_EVENT_HDR_SIZE);
			matched = true;
		}
		if(matched == false){
			if(event == 0x3e){
				hci_print_le_scan_result(skb);
			}else if(event == 0x02 || event == 0x22 || event == 0x2f){
				hci_print_classic_scan_result(skb);
			}
			hci_deliver_raw(hci_dev, skb);
			continue;
		}
		cancel_delayed_work(&hci_dev->cmd_timer);
		if(request_cb->hci.req_flags & HCI_REQ_SKB){
			complete_skb = request_cb->hci.req_complete_skb;
			if(complete_skb != NULL){
				complete_skb(hci_dev, status, opcode, skb);
			}
		}else{
			complete = request_cb->hci.req_complete;
			if(complete != NULL){
				complete(hci_dev, status, opcode);
			}
		}
		kfree_skb(hci_dev->sent_cmd);
		hci_dev->sent_cmd = NULL;
		kfree_skb(skb);
	}
}

/* hci_cmd_work: workqueue used for transmitting an HCI message to the firmware */
static void hci_cmd_work(struct work_struct *work){
	int ret = 0;
	u16 opcode = 0;
	u8 req_flags = 0;
	struct sk_buff *skb = NULL;
	struct hci_dev *hci_dev = NULL;
	struct bt_skb_cb *cb = NULL;
	hci_req_complete_t complete = NULL;
	hci_req_complete_skb_t complete_skb = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		return;
	}
	if(atomic_load(&hci_dev->cmd_cnt) <= 0){
		return;
	}
	skb = skb_dequeue(&hci_dev->cmd_q);
	if(skb != NULL){
		atomic_fetch_sub(&hci_dev->cmd_cnt, 1);
		cb = (struct bt_skb_cb *)skb->cb;
		req_flags = cb->hci.req_flags;
		opcode = cb->hci.opcode;
		complete = cb->hci.req_complete;
		complete_skb = cb->hci.req_complete_skb;
		kfree_skb(hci_dev->sent_cmd);
		hci_dev->sent_cmd = skb_get(skb);
		if(req_flags & HCI_REQ_START){
			kfree_skb(hci_dev->req_skb);
			hci_dev->req_skb = skb_get(skb);
		}
		ret = hci_send_frame(hci_dev, skb);
		if(ret < 0){
			if(req_flags & HCI_REQ_SKB){
				if(complete_skb != NULL){
					complete_skb(hci_dev, 0x1f, opcode, NULL);
				}
			}else{
				if(complete != NULL){
					complete(hci_dev, 0x1f, opcode);
				}
			}
			kfree_skb(hci_dev->sent_cmd);
			hci_dev->sent_cmd = NULL;
			atomic_fetch_add(&hci_dev->cmd_cnt, 1);
			return;
		}
		if(req_flags & HCI_REQ_START){
			mod_delayed_work_on(0, hci_dev->workqueue, &hci_dev->cmd_timer, jiffies_to_msecs(HCI_CMD_TIMEOUT));
		}
	}
}

static void hci_tx_work(struct work_struct *work){
	int ret = 0;
	struct hci_dev *hci_dev = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		return;
	}
	ret = test_bit(HCI_RUNNING, &hci_dev->flags);
}

static void hci_power_on(struct work_struct *work){
	int ret = 0;
	struct hci_dev *hci_dev = NULL;
	int (*open)(struct hci_dev *) = NULL;
	int (*close)(struct hci_dev *) = NULL;
	int (*setup)(struct hci_dev *) = NULL;
	int (*post_init)(struct hci_dev *) = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		return;
	}
	if(test_bit(HCI_RUNNING, &hci_dev->flags)){
		return;
	}
	open = hci_dev->open;
	close = hci_dev->close;
	setup = hci_dev->setup;
	post_init = hci_dev->post_init;
	if(open == NULL){
		return;
	}

	set_bit(HCI_INIT, &hci_dev->flags);
	ret = open(hci_dev);
	if(ret){
		goto error;
	}
	set_bit(HCI_RUNNING, &hci_dev->flags);
	atomic_store(&hci_dev->cmd_cnt, 1);
	if(setup != NULL){
		ret = setup(hci_dev);
		if(ret){
			goto close;
		}
	}
	if(post_init != NULL){
		ret = post_init(hci_dev);
		if(ret){
			goto close;
		}
	}
	clear_bit(HCI_INIT, &hci_dev->flags);
	set_bit(HCI_UP, &hci_dev->flags);
	hci_publish_state(hci_dev, 0);
	return;

	close:
	if(close != NULL){
		close(hci_dev);
	}
	clear_bit(HCI_RUNNING, &hci_dev->flags);
	clear_bit(HCI_UP, &hci_dev->flags);
	error:
	clear_bit(HCI_INIT, &hci_dev->flags);
	hci_publish_state(hci_dev, ret == 0 ? -EIO : ret);
}

/* hci_error_reset: workqueue used for reset the driver in case of an error */
static hci_error_reset(struct work_struct *work){
	int ret = 0;
	struct hci_dev *hci_dev = NULL;
	int (*close)(struct hci_dev *) = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		ret = -EINVAL;
		return ret;
	}
	close = hci_dev->close;
	hci_cmd_sync_cancel(hci_dev, EIO);
	if(test_and_clear_bit(HCI_RUNNING, &hci_dev->flags) && close != NULL){
		ret = close(hci_dev);
	}
	clear_bit(HCI_UP, &hci_dev->flags);
	queue_work(hci_dev->req_workqueue, &hci_dev->power_on);
	return ret;
}

/* hci_power_off: workqueue used for powering off the device */
static void hci_power_off(struct work_struct *work){
	int ret = 0;
	struct hci_dev *hci_dev = NULL;
	int (*close)(struct hci_dev *) = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		return;
	}
	close = hci_dev->close;
	hci_cmd_sync_cancel(hci_dev, ENETDOWN);
	if(test_and_clear_bit(HCI_RUNNING, &hci_dev->flags) && close != NULL){
		ret = close(hci_dev);
	}
	clear_bit(HCI_UP, &hci_dev->flags);
}

static void hci_cmd_timeout(struct work_struct *work){
	int ret = 0;
	struct hci_dev *hci_dev = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		return;
	}
	hci_cmd_sync_cancel(hci_dev, ETIMEDOUT);
	ret = queue_work(hci_dev->workqueue, &hci_dev->error_reset);
}

static void hci_ncmd_timeout(struct work_struct *work){
	int ret = 0;
	struct hci_dev *hci_dev = NULL;

	hci_dev = director.hci_dev;
	if(hci_dev == NULL){
		return;
	}
	atomic_store(&hci_dev->cmd_cnt, 1);
	ret = queue_work(hci_dev->workqueue, &hci_dev->cmd_work);
}

static int hci_init_work(void *address, work_func_t function){
	int ret = 0;
	struct work_struct *work = NULL;

	if(address == NULL || function == NULL){
		ret = -EINVAL;
		return ret;
	}
	work = address;
	atomic_store(&work->data, 0);
	INIT_LIST_HEAD(&work->entry);
	work->func = function;
	return ret;
}

static int hci_init_delayed_work(void *address, work_func_t function){
	int ret = 0;
	struct delayed_work *work = NULL;

	if(address == NULL){
		ret = -EINVAL;
		return ret;
	}
	work = address;
	ret = hci_init_work(&work->work, function);
	work->expires.tv_sec = 0;
	work->expires.tv_nsec = 0;
	return ret;
}

static void hci_cmd_sync_init(struct hci_dev *hci_dev){
	INIT_WORK(&hci_dev->cmd_sync_work, hci_cmd_sync_work);
	INIT_LIST_HEAD(&hci_dev->cmd_sync_work_list);
	mutex_init(&hci_dev->cmd_sync_work_lock, "cmd_sync_work_lock", NULL);
	mutex_init(&hci_dev->unregister_lock, "unregister_lock", NULL);
}

static int hci_scan_mode(struct hci_dev *hci_dev){
	int ret = true;
	u8 *commands = NULL;
	struct sk_buff *skb = NULL;

	skb = __hci_cmd_sync(hci_dev, 0x1002, 0, NULL, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		return ret;
	}
	if(skb->len >= 65 && skb->data[0] == 0){
		commands = skb->data + 1;
		if((commands[37] & 0x60) == 0x60){
			ret = 2;
		}else if((commands[26] & 0x0c) == 0x0c){
			ret = 1;
		}else if(commands[0] & 0x01){
			ret = 0;
		}else{
			ret = -EOPNOTSUPP;
		}
	}
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

/* __hci_scan_start: start a bluetooth scan */
static int __hci_scan_start(struct hci_dev *hci_dev, bool active){
	int ret = 0;
	int mode = 0;
	struct sk_buff *skb = NULL;
	u8 inquiry[5] = {0x33, 0x8b, 0x9e, 0x08, 0};
	u8 event_mask[8] = {0x03, 0, 0, 0, 0x02, 0x40, 0, 0x20};
	u8 le_event_mask[8] = {0x02, 0x10, 0, 0, 0, 0, 0, 0};
	struct le_ext_scan_params ext_params = {
		.own_addr_type = 0,
		.filter_policy = 0,
		.scanning_phys = 1,
		.type = active ? 1 : 0,
		.interval = cpu_to_le16(0x0010),
		.window = cpu_to_le16(0x0010),
	};
	struct le_ext_scan_enable ext_enable = {
		.enable = 1,
		.filter_duplicates = 0,
		.duration = 0,
		.period = 0,
	};
	struct le_scan_params params = {
		.type = active ? 1 : 0,
		.interval = cpu_to_le16(0x0010),
		.window = cpu_to_le16(0x0010),
		.own_addr_type = 0,
		.filter_policy = 0,
	};
	struct le_scan_enable enable = {
		.enable = 1,
		.filter_duplicates = 0,
	};

	skb = __hci_cmd_sync(hci_dev, 0x0c01, sizeof(event_mask), event_mask, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	kfree_skb(skb);
	mode = hci_scan_mode(hci_dev);
	if(mode < 0){
		return mode;
	}
	if(mode == 0){
		skb = __hci_cmd_sync(hci_dev, 0x0401, sizeof(inquiry), inquiry, HCI_CMD_TIMEOUT);
		if(IS_ERR(skb)){
			ret = PTR_ERR(skb);
			return ret;
		}
		kfree_skb(skb);
		return ret;
	}
	skb = __hci_cmd_sync(hci_dev, 0x2001, sizeof(le_event_mask), le_event_mask, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	kfree_skb(skb);
	if(mode == 2){
		skb = __hci_cmd_sync(hci_dev, HCI_OP_LE_SET_EXT_SCAN_PARAMS, sizeof(ext_params), &ext_params, HCI_CMD_TIMEOUT);
		if(IS_ERR(skb)){
			ret = PTR_ERR(skb);
			return ret;
		}
		kfree_skb(skb);
		skb = __hci_cmd_sync(hci_dev, HCI_OP_LE_SET_EXT_SCAN_ENABLE, sizeof(ext_enable), &ext_enable, HCI_CMD_TIMEOUT);
		if(IS_ERR(skb)){
			ret = PTR_ERR(skb);
			return ret;
		}
		kfree_skb(skb);
		return ret;
	}
	skb = __hci_cmd_sync(hci_dev, 0x200b, sizeof(params), &params, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	kfree_skb(skb);
	skb = __hci_cmd_sync(hci_dev, 0x200c, sizeof(enable), &enable, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

/* __hci_scan_stop: stop an ongoing bluetooth scan */
static int __hci_scan_stop(struct hci_dev *hci_dev){
	int ret = 0;
	int mode = 0;
	struct sk_buff *skb = NULL;
	struct le_ext_scan_enable ext_enable = {
		.enable = 0,
		.filter_duplicates = 0,
		.duration = 0,
		.period = 0,
	};
	struct le_scan_enable enable = {
		.enable = 0,
		.filter_duplicates = 0,
	};

	/* this function does almost the same of 'hci_scan_start' but it swap the 'enable' field */
	mode = hci_scan_mode(hci_dev);
	if(mode < 0){
		return mode;
	}
	if(mode == 0){
		skb = __hci_cmd_sync(hci_dev, 0x0402, 0, NULL, HCI_CMD_TIMEOUT);
	}else if(mode == 2){
		skb = __hci_cmd_sync(hci_dev, HCI_OP_LE_SET_EXT_SCAN_ENABLE, sizeof(ext_enable), &ext_enable, HCI_CMD_TIMEOUT);
	}else{
		skb = __hci_cmd_sync(hci_dev, 0x200c, sizeof(enable), &enable, HCI_CMD_TIMEOUT);
	}
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

static int __hci_read_name(struct hci_dev *hci_dev){
	int ret = 0;
	struct sk_buff *skb = NULL;

	skb = __hci_cmd_sync(hci_dev, HCI_OP_READ_LOCAL_NAME, 0, NULL, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb->len < 249 || skb->data[0] != 0){
		ret = -EIO;
		goto out;
	}
	printf("[*] bluetooth name: %.*s\n", 248, skb->data + 1);
	out:
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

static int __hci_read_bdaddr(struct hci_dev *hci_dev){
	int ret = 0;
	u8 *addr = NULL;
	struct sk_buff *skb = NULL;

	skb = __hci_cmd_sync(hci_dev, HCI_OP_READ_BD_ADDR, 0, NULL, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb->len < 7 || skb->data[0] != 0){
		ret = -EIO;
		goto out;
	}

	addr = skb->data + 1;
	printf("[*] bluetooth address: %02x:%02x:%02x:%02x:%02x:%02x\n", addr[5], addr[4], addr[3], addr[2], addr[1], addr[0]);

	out:
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

static int __hci_reset(struct hci_dev *hci_dev){
	int ret = 0;
	struct sk_buff *skb = NULL;

	skb = __hci_cmd_sync(hci_dev, HCI_OP_RESET, 0, NULL, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}

	if(skb->len < 1 || skb->data[0] != 0){
		ret = -EIO;
	}
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

static int __hci_read_rssi(struct hci_dev *hci_dev, u16 handle){
	int ret = 0;
	__le16 cp = 0;
	struct sk_buff *skb = NULL;

	cp = cpu_to_le16(handle);
	skb = __hci_cmd_sync(hci_dev, HCI_OP_READ_RSSI, sizeof(cp), &cp, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb->len < 4 || skb->data[0] != 0){
		ret = -EIO;
		goto out;
	}

	printf("[*] rssi=%d for handle %x\n", (s8)skb->data[3], get_unaligned_le16(skb->data + 1));

	out:
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

static int __hci_disconnect(struct hci_dev *hci_dev, u16 handle){
	int ret = 0;
	struct {
		__le16 handle;
		u8 reason;
	} __packed cp = {
		.handle = cpu_to_le16(handle),
		.reason = HCI_ERROR_REMOTE_USER_TERM,
	};
	struct sk_buff *skb = NULL;

	skb = __hci_cmd_sync(hci_dev, HCI_OP_DISCONNECT, sizeof(cp), &cp, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

static int __hci_advertise(struct hci_dev *hci_dev, const char *name){
	int ret = 0;
	u8 len = 0;
	struct sk_buff *skb = NULL;
	struct {
		u8 length;
		u8 data[31];
	} __packed data = {};
	u8 enable = 1;

	data.data[0] = 2;
	data.data[1] = 0x01;
	data.data[2] = 0x06;
	data.length = 3;

	if(name != NULL){
		len = strnlen(name, 26);
		data.data[3] = len + 1;
		data.data[4] = 0x09;
		memcpy(data.data + 5, name, len);
		data.length += len + 2;
	}

	skb = __hci_cmd_sync(hci_dev, HCI_OP_LE_SET_ADV_DATA, sizeof(data), &data, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb->len < 1 || skb->data[0] != 0){
		ret = -EIO;
	}
	kfree_skb(skb);
	if(ret != 0){
		return ret;
	}

	skb = __hci_cmd_sync(hci_dev, HCI_OP_LE_SET_ADV_ENABLE, sizeof(enable), &enable, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb->len < 1 || skb->data[0] != 0){
		ret = -EIO;
	}
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}

static int __hci_advertise_stop(struct hci_dev *hci_dev){
	int ret = 0;
	u8 enable = 0;
	struct sk_buff *skb = NULL;

	skb = __hci_cmd_sync(hci_dev, HCI_OP_LE_SET_ADV_ENABLE, sizeof(enable), &enable, HCI_CMD_TIMEOUT);
	if(IS_ERR(skb)){
		ret = PTR_ERR(skb);
		return ret;
	}
	if(skb->len < 1 || skb->data[0] != 0){
		ret = -EIO;
	}
	if(skb != NULL){
		kfree_skb(skb);
	}
	return ret;
}
