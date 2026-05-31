#ifndef CAN_UDS_H
#define CAN_UDS_H

#define UDS_SID_READ_DTC_REQ    0x19U
#define UDS_SID_CLEAR_DTC_REQ   0x14U
#define UDS_SID_WRITE_DTC_REQ   0x2EU

/* 응답번호: 요청 SID + 0x40 */
#define UDS_SID_READ_DTC_RES    0x59U
#define UDS_SID_CLEAR_DTC_RES   0x54U
#define UDS_SID_WRITE_DTC_RES   0x6EU

extern void CAN_UDS_Process(void);

#endif
