#ifndef MQ_MSG_H
#define MQ_MSG_H

/* charge 与 thread_led 共享的 mq 消息协议。
 * 注意: 修改本结构体后需删除 /dev/mqueue/charge_mq 重建队列，
 * 否则 msgsize 不匹配会 EINVAL。 */

typedef enum {
    MSG_BATTERY,      /* charge 每秒发送的电量 percent (0~100) */
    MSG_TEMPERATURE,  /* thread_led 内部线程发送的温度 ℃ */
} MsgType;

typedef struct {
    MsgType type;
    float   value;
} Message;

#endif
