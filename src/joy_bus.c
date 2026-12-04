#include "joy_bus.hh"

#include "gbaio.h"

JoyBusCommand * gCurrentJoyBusCommand;
JoyBusContext * gJoyBusContext;

void InitializeJoyBusContext(JoyBusContext * context)
{
    gJoyBusContext = context;
    context->state = 0;
    ResetJoyBusCommandQueue();
    gJoyBusContext->local_code = 0;
    gJoyBusContext->remote_code = 0;
}

asm_unified(
    ".include \"asm/macro.inc\"\n"
    ".include \"asm/gba.inc\"\n"
);

void ResetJoyBusLinkRegisters(void)
{
#if defined(REGION_EU) || defined(REGION_DE)
    REG_SIOCNT = SIO_MULTI_MODE | SIO_INTR_ENABLE;
    REG_RCNT = 0;
#endif
}

void StartJoyBusCommunication(void)
{
    JoyBusContext * context = gJoyBusContext;
    JoyBusCommand command;
    if (context->state == 0) {
        context->state = 1;
        context->active_operation = 0;
        context->completed_result = 0;
        context->reported_halfwords = 0;
        context->total_halfwords = 1;
        context->result = 0;
        context->transferred_halfwords = 0;
        context->handling_suspended = 0;
        context->register_retry_ticks = 0;
        context->command_timeout_ticks = 0;
        // The native initializer sets only kind; do not zero the payload.
        command.kind = 0;
        EnqueueJoyBusCommand(&command);
        ConfigureJoyBusRegisters(0, 0);
        EnableJoyBusInterrupt();
    }
}

void StopJoyBusCommunication(void)
{
    JoyBusContext * context = gJoyBusContext;
    if (context->state != 0) {
        context->state = 0;
        DisableJoyBusInterrupt();
    }
}

void UpdateJoyBusCommunication(void)
{
    if (gJoyBusContext->state != 0) {
        gJoyBusContext->reported_halfwords = gJoyBusContext->transferred_halfwords;
        if (gCurrentJoyBusCommand->kind == 0) {
            if (!IsJoyBusCommandQueueEmpty() && gJoyBusContext->result == 0) {
                AdvanceJoyBusCommandQueue();
                gJoyBusContext->command_timeout_ticks = 0;
            } else if (gJoyBusContext->active_operation != 0) {
                gJoyBusContext->active_operation = 0;
                gJoyBusContext->completed_result = gJoyBusContext->result;
                gJoyBusContext->result = 0;
                ClearJoyBusCommandQueue();
            }
        }
        ++gJoyBusContext->register_retry_ticks;
        if (gJoyBusContext->register_retry_ticks > 10) {
            gJoyBusContext->register_retry_ticks = 0;
            if (gCurrentJoyBusCommand->kind != 0) {
                if (gCurrentJoyBusCommand->kind == 1)
                    ConfigureJoyBusRegisters(1, 0);
                else
                    ConfigureJoyBusRegisters(1, 1);
            }
        }
        ++gJoyBusContext->command_timeout_ticks;
        if (gCurrentJoyBusCommand->kind > 1
            && gJoyBusContext->command_timeout_ticks > 180) {
            func_080D0A94(11);
            gJoyBusContext->active_operation = 0;
            gJoyBusContext->completed_result = 10;
            gJoyBusContext->result = 0;
            ClearJoyBusCommandQueue();
        }
    }
}



void func_080D0444(u32 a, u32 b)
{
    gJoyBusContext->local_code = a;
    gJoyBusContext->remote_code = b;
}

void func_080D0454(u32 mode)
{
    JoyBusCommand command;

    gJoyBusContext->active_operation = 1;
    command.kind = 1;
    EnqueueJoyBusCommand(&command);

    command.kind = 3;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void QueueJoyBusSend(void const * buffer, u32 size)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = 2;
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 2;
    command.buffer = buffer;
    size += 1;
    size >>= 1;
    command.halfword_count = size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    gJoyBusContext->reported_halfwords = 0;
    gJoyBusContext->total_halfwords = size;
    gJoyBusContext->transferred_halfwords = 0;
}

void QueueJoyBusReceive(void * buffer, u32 size)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = 3;
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 3;
    command.buffer = buffer;
    size += 1;
    size >>= 1;
    command.halfword_count = size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    gJoyBusContext->reported_halfwords = 0;
    gJoyBusContext->total_halfwords = size;
    gJoyBusContext->transferred_halfwords = 0;
}



void QueueJoyBusTransfer(void const * outgoing, u32 outgoing_size,
    void * incoming, u32 incoming_size)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = 4;
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 3;
    command.buffer = incoming;
    incoming_size += 1;
    incoming_size >>= 1;
    command.halfword_count = incoming_size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 2;
    command.buffer = outgoing;
    outgoing_size += 1;
    outgoing_size >>= 1;
    command.halfword_count = outgoing_size;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    gJoyBusContext->reported_halfwords = 0;
    gJoyBusContext->total_halfwords = outgoing_size + incoming_size;
    gJoyBusContext->transferred_halfwords = 0;
}

#if defined(REGION_JP)

void func_080D05DC(void)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = 5;
    if (gJoyBusContext->unk_30 != 0)
    {
        command.kind = 1;
        EnqueueJoyBusCommand(&command);
    }
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 3;
    command.buffer = &gJoyBusContext->unk_2C;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 2;
    command.buffer = &gJoyBusContext->unk_28;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void func_080D0644(u32 value, u32 mode)
{
    gJoyBusContext->unk_28[0] = value & 0xFF;
    gJoyBusContext->unk_28[1] = (value >> 8) & 0xFF;
    gJoyBusContext->unk_28[2] = (value >> 16) & 0xFF;
    gJoyBusContext->unk_28[3] = (value >> 24) & 0xFF;
    gJoyBusContext->unk_30 = mode;
    func_080D05DC();
}

u32 func_080D0678(void)
{
    return (u32)gJoyBusContext->unk_2C[0]
        | ((u32)gJoyBusContext->unk_2C[1] << 8)
        | ((u32)gJoyBusContext->unk_2C[2] << 16)
        | ((u32)gJoyBusContext->unk_2C[3] << 24);
}

void func_080D06A8(void)
{
    func_080D0A94(0xB);
}

u32 func_080D06B4(void)
{
    return gJoyBusContext->active_operation == 0;
}

u32 func_080D06D0(void)
{
    return gJoyBusContext->completed_result;
}

static u32 func_080CFF60(void)
{
    if (gJoyBusContext->total_halfwords == 0)
        return 0;
    return gJoyBusContext->reported_halfwords * 100 / gJoyBusContext->total_halfwords;
}

#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)

void func_080D05DC(void)
{
    JoyBusCommand command;
    gJoyBusContext->active_operation = 5;
    if (gJoyBusContext->unk_30 != 0)
    {
        command.kind = 1;
        EnqueueJoyBusCommand(&command);
    }
    command.kind = 4;
    command.buffer = &gJoyBusContext->unk_24;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 3;
    command.buffer = &gJoyBusContext->unk_2C;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
    command.kind = 2;
    command.buffer = &gJoyBusContext->unk_28;
    command.halfword_count = 2;
    command.checksum = 0;
    EnqueueJoyBusCommand(&command);
}

void func_080D0644(u32 value, u32 mode)
{
    gJoyBusContext->unk_28[0] = value & 0xFF;
    gJoyBusContext->unk_28[1] = (value >> 8) & 0xFF;
    gJoyBusContext->unk_28[2] = (value >> 16) & 0xFF;
    gJoyBusContext->unk_28[3] = (value >> 24) & 0xFF;
    gJoyBusContext->unk_30 = mode;
    func_080D05DC();
}

u32 func_080D0678(void)
{
    return (u32)gJoyBusContext->unk_2C[0]
        | ((u32)gJoyBusContext->unk_2C[1] << 8)
        | ((u32)gJoyBusContext->unk_2C[2] << 16)
        | ((u32)gJoyBusContext->unk_2C[3] << 24);
}

void func_080D06A8(void)
{
    func_080D0A94(0xB);
}

u32 func_080D06B4(void)
{
    return gJoyBusContext->active_operation == 0;
}

u32 func_080D06D0(void)
{
    return gJoyBusContext->completed_result;
}

static u32 func_080CFF60(void)
{
    if (gJoyBusContext->total_halfwords == 0)
        return 0;
    return gJoyBusContext->reported_halfwords * 100 / gJoyBusContext->total_halfwords;
}

#endif

void HandleJoyBusInterrupt(void)
{
    enum {
        JOY_BUS_RESET_EVENT = 1,
        JOY_BUS_RECEIVE_EVENT = 2,
        JOY_BUS_SEND_EVENT = 4,
    };
    u32 result = 0;
    u32 events = REG_JOYCNT;
    if (gJoyBusContext->handling_suspended == 0) {
        if (events & JOY_BUS_RECEIVE_EVENT) {
            u32 received = REG_JOY_RECV;
            result = HandleJoyBusReceivedPacket(&received);
        }
        if (result == 0 && (events & JOY_BUS_SEND_EVENT))
            result = HandleJoyBusSend();
        if (events & JOY_BUS_RESET_EVENT)
            HandleJoyBusResetSignal();
    }
    if (result != 0) {
        REG_JOYSTAT = 0;
        FinishJoyBusCommand(result);
    }
    REG_JOYCNT = events;
    gJoyBusContext->register_retry_ticks = 0;
    gJoyBusContext->command_timeout_ticks = 0;
}

asm_unified(
    "    thumb_func_start HandleJoyBusReceivedPacket\n"
    "HandleJoyBusReceivedPacket:\n"
    "    push {r4, r5, lr}\n"
    "    sub sp, #8\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, .Ljoy_receive_0020\n"
    "    ldr r2, [r0]\n"
    "    ldr r1, [r2]\n"
    "    adds r5, r0, #0\n"
    "    cmp r1, #4\n"
    "    bls .Ljoy_receive_0014\n"
    "    b .Ljoy_receive_0180\n"
    ".Ljoy_receive_0014:\n"
    "    ldr r0, [r2]\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Ljoy_receive_0024\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Ljoy_receive_0020: .word gCurrentJoyBusCommand\n"
    ".Ljoy_receive_0024: .word .Ljoy_receive_0028\n"
    ".Ljoy_receive_0028: @ jump table\n"
    "    .word .Ljoy_receive_0184 @ case 0\n"
    "    .word .Ljoy_receive_003C @ case 1\n"
    "    .word .Ljoy_receive_0070 @ case 2\n"
    "    .word .Ljoy_receive_00AE @ case 3\n"
    "    .word .Ljoy_receive_0070 @ case 4\n"
    ".Ljoy_receive_003C:\n"
    "    ldr r0, [r5]\n"
    "    ldr r0, [r0, #4]\n"
    "    cmp r0, #1\n"
    "    bhi .Ljoy_receive_0046\n"
    "    b .Ljoy_receive_0184\n"
    ".Ljoy_receive_0046:\n"
    "    cmp r0, #2\n"
    "    beq .Ljoy_receive_004C\n"
    "    b .Ljoy_receive_0184\n"
    ".Ljoy_receive_004C:\n"
    "    ldr r0, .Ljoy_receive_005C\n"
    "    ldr r0, [r0]\n"
    "    ldr r1, [r3]\n"
    "    ldr r0, [r0, #8]\n"
    "    cmp r1, r0\n"
    "    beq .Ljoy_receive_0060\n"
    "    movs r0, #1\n"
    "    b .Ljoy_receive_0186\n"
    "    .align 2, 0\n"
    ".Ljoy_receive_005C: .word gJoyBusContext\n"
    ".Ljoy_receive_0060:\n"
    "    ldr r1, .Ljoy_receive_006C\n"
    "    movs r0, #0x30\n"
    "    strh r0, [r1]\n"
    ".Ljoy_receive_0066:\n"
    "    bl ResetJoyBusCommandResult\n"
    "    b .Ljoy_receive_0184\n"
    "    .align 2, 0\n"
    ".Ljoy_receive_006C: .word REG_JOYSTAT\n"
    ".Ljoy_receive_0070:\n"
    "    ldr r4, [r5]\n"
    "    ldr r0, [r4, #4]\n"
    "    cmp r0, #1\n"
    "    beq .Ljoy_receive_00AA\n"
    "    cmp r0, #1\n"
    "    blo .Ljoy_receive_0082\n"
    "    cmp r0, #2\n"
    "    beq .Ljoy_receive_00A4\n"
    "    b .Ljoy_receive_0184\n"
    ".Ljoy_receive_0082:\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0x42\n"
    "    bne .Ljoy_receive_009C\n"
    "    ldrb r0, [r3, #2]\n"
    "    ldrb r1, [r3, #3]\n"
    "    lsls r1, r1, #8\n"
    "    orrs r0, r1\n"
    "    ldr r1, [r4, #0x18]\n"
    "    cmp r0, r1\n"
    "    bne .Ljoy_receive_00D4\n"
    "    mov r1, sp\n"
    "    movs r2, #0x43\n"
    "    b .Ljoy_receive_0160\n"
    ".Ljoy_receive_009C:\n"
    "    cmp r0, #0x41\n"
    "    bne .Ljoy_receive_0184\n"
    "    movs r0, #5\n"
    "    b .Ljoy_receive_0186\n"
    ".Ljoy_receive_00A4:\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0x46\n"
    "    beq .Ljoy_receive_0066\n"
    ".Ljoy_receive_00AA:\n"
    "    movs r0, #7\n"
    "    b .Ljoy_receive_0186\n"
    ".Ljoy_receive_00AE:\n"
    "    ldr r4, [r5]\n"
    "    ldr r0, [r4, #4]\n"
    "    cmp r0, #1\n"
    "    beq .Ljoy_receive_00E6\n"
    "    cmp r0, #1\n"
    "    blo .Ljoy_receive_00C0\n"
    "    cmp r0, #2\n"
    "    beq .Ljoy_receive_017C\n"
    "    b .Ljoy_receive_0184\n"
    ".Ljoy_receive_00C0:\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0x41\n"
    "    bne .Ljoy_receive_00DE\n"
    "    ldrb r0, [r3, #2]\n"
    "    ldrb r1, [r3, #3]\n"
    "    lsls r1, r1, #8\n"
    "    orrs r0, r1\n"
    "    ldr r1, [r4, #0x18]\n"
    "    cmp r0, r1\n"
    "    beq .Ljoy_receive_00D8\n"
    ".Ljoy_receive_00D4:\n"
    "    movs r0, #4\n"
    "    b .Ljoy_receive_0186\n"
    ".Ljoy_receive_00D8:\n"
    "    mov r1, sp\n"
    "    movs r2, #0x43\n"
    "    b .Ljoy_receive_0160\n"
    ".Ljoy_receive_00DE:\n"
    "    cmp r0, #0x42\n"
    "    bne .Ljoy_receive_0184\n"
    "    movs r0, #6\n"
    "    b .Ljoy_receive_0186\n"
    ".Ljoy_receive_00E6:\n"
    "    ldr r1, [r4, #8]\n"
    "    ldr r0, [r4, #0x18]\n"
    "    cmp r1, r0\n"
    "    bhs .Ljoy_receive_0144\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0x44\n"
    "    bne .Ljoy_receive_017C\n"
    "    ldrb r0, [r3, #1]\n"
    "    ldr r1, [r4, #8]\n"
    "    movs r2, #0xff\n"
    "    ands r1, r2\n"
    "    cmp r0, r1\n"
    "    bne .Ljoy_receive_017C\n"
    "    ldr r0, [r4, #8]\n"
    "    lsls r0, r0, #1\n"
    "    ldr r1, [r4, #0x10]\n"
    "    adds r0, r0, r1\n"
    "    ldrb r1, [r3, #2]\n"
    "    strb r1, [r0]\n"
    "    ldrb r1, [r3, #3]\n"
    "    strb r1, [r0, #1]\n"
    "    ldr r2, [r5]\n"
    "    ldr r0, [r2, #8]\n"
    "    lsls r0, r0, #1\n"
    "    ldr r1, [r2, #0x10]\n"
    "    adds r0, r0, r1\n"
    "    ldrb r1, [r0]\n"
    "    ldrb r0, [r0, #1]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r1, r0\n"
    "    ldrh r0, [r2, #0x1c]\n"
    "    adds r1, r1, r0\n"
    "    strh r1, [r2, #0x1c]\n"
    "    ldr r0, [r2, #8]\n"
    "    adds r0, #1\n"
    "    str r0, [r2, #8]\n"
    "    ldr r0, .Ljoy_receive_0140\n"
    "    ldr r1, [r0]\n"
    "    movs r0, #0xc2\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r1, r0\n"
    "    ldr r0, [r1]\n"
    "    adds r0, #1\n"
    "    str r0, [r1]\n"
    "    b .Ljoy_receive_0184\n"
    "    .align 2, 0\n"
    ".Ljoy_receive_0140: .word gJoyBusContext\n"
    ".Ljoy_receive_0144:\n"
    "    ldrb r0, [r3]\n"
    "    cmp r0, #0x45\n"
    "    bne .Ljoy_receive_017C\n"
    "    ldrb r0, [r3, #2]\n"
    "    ldrb r1, [r3, #3]\n"
    "    lsls r1, r1, #8\n"
    "    orrs r0, r1\n"
    "    ldrh r1, [r4, #0x1c]\n"
    "    cmp r1, r0\n"
    "    beq .Ljoy_receive_015C\n"
    "    movs r0, #3\n"
    "    b .Ljoy_receive_0186\n"
    ".Ljoy_receive_015C:\n"
    "    mov r1, sp\n"
    "    movs r2, #0x46\n"
    ".Ljoy_receive_0160:\n"
    "    movs r0, #0\n"
    "    strb r2, [r1]\n"
    "    strb r0, [r1, #1]\n"
    "    strb r0, [r1, #2]\n"
    "    strb r0, [r1, #3]\n"
    "    ldr r1, .Ljoy_receive_0178\n"
    "    ldr r0, [sp]\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r4, #4]\n"
    "    adds r0, #1\n"
    "    str r0, [r4, #4]\n"
    "    b .Ljoy_receive_0184\n"
    "    .align 2, 0\n"
    ".Ljoy_receive_0178: .word REG_JOY_TRANS\n"
    ".Ljoy_receive_017C:\n"
    "    movs r0, #8\n"
    "    b .Ljoy_receive_0186\n"
    ".Ljoy_receive_0180:\n"
    "    movs r0, #9\n"
    "    b .Ljoy_receive_0186\n"
    ".Ljoy_receive_0184:\n"
    "    movs r0, #0\n"
    ".Ljoy_receive_0186:\n"
    "    add sp, #8\n"
    "    pop {r4, r5}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    .align 2, 0\n"
    "    thumb_func_start HandleJoyBusSend\n"
    "HandleJoyBusSend:\n"
    "    push {r4, r5, lr}\n"
    "    sub sp, #4\n"
    "    ldr r0, .Ljoy_send_001C\n"
    "    ldr r2, [r0]\n"
    "    ldr r1, [r2]\n"
    "    adds r3, r0, #0\n"
    "    cmp r1, #4\n"
    "    bhi .Ljoy_send_00EA\n"
    "    ldr r0, [r2]\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .Ljoy_send_0020\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    .align 2, 0\n"
    ".Ljoy_send_001C: .word gCurrentJoyBusCommand\n"
    ".Ljoy_send_0020: .word .Ljoy_send_0024\n"
    ".Ljoy_send_0024: @ jump table\n"
    "    .word .Ljoy_send_00EE @ case 0\n"
    "    .word .Ljoy_send_0038 @ case 1\n"
    "    .word .Ljoy_send_0048 @ case 2\n"
    "    .word .Ljoy_send_00D8 @ case 3\n"
    "    .word .Ljoy_send_0048 @ case 4\n"
    ".Ljoy_send_0038:\n"
    "    ldr r1, [r3]\n"
    "    ldr r0, [r1, #4]\n"
    "    cmp r0, #1\n"
    "    bne .Ljoy_send_00EE\n"
    "    ldr r0, [r1, #4]\n"
    "    adds r0, #1\n"
    "    str r0, [r1, #4]\n"
    "    b .Ljoy_send_00EE\n"
    ".Ljoy_send_0048:\n"
    "    ldr r5, [r3]\n"
    "    ldr r0, [r5, #4]\n"
    "    cmp r0, #1\n"
    "    bne .Ljoy_send_00EE\n"
    "    ldr r1, [r5, #8]\n"
    "    ldr r0, [r5, #0x18]\n"
    "    cmp r1, r0\n"
    "    bhs .Ljoy_send_00B4\n"
    "    ldr r1, [r5, #8]\n"
    "    mov r2, sp\n"
    "    movs r3, #0x44\n"
    "    ldr r4, [r5, #8]\n"
    "    lsls r1, r1, #1\n"
    "    ldr r0, [r5, #0x10]\n"
    "    adds r1, r1, r0\n"
    "    strb r3, [r2]\n"
    "    strb r4, [r2, #1]\n"
    "    ldrb r0, [r1]\n"
    "    strb r0, [r2, #2]\n"
    "    ldrb r0, [r1, #1]\n"
    "    strb r0, [r2, #3]\n"
    "    ldr r0, [r5, #8]\n"
    "    lsls r0, r0, #1\n"
    "    ldr r1, [r5, #0x10]\n"
    "    adds r0, r0, r1\n"
    "    ldrb r1, [r0]\n"
    "    ldrb r0, [r0, #1]\n"
    "    lsls r0, r0, #8\n"
    "    orrs r1, r0\n"
    "    ldrh r0, [r5, #0x1c]\n"
    "    adds r1, r1, r0\n"
    "    strh r1, [r5, #0x1c]\n"
    "    ldr r1, .Ljoy_send_00AC\n"
    "    ldr r0, [sp]\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r5, #8]\n"
    "    adds r0, #1\n"
    "    str r0, [r5, #8]\n"
    "    ldr r0, [r5]\n"
    "    cmp r0, #4\n"
    "    beq .Ljoy_send_00EE\n"
    "    ldr r0, .Ljoy_send_00B0\n"
    "    ldr r1, [r0]\n"
    "    movs r0, #0xc2\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r1, r0\n"
    "    ldr r0, [r1]\n"
    "    adds r0, #1\n"
    "    str r0, [r1]\n"
    "    b .Ljoy_send_00EE\n"
    "    .align 2, 0\n"
    ".Ljoy_send_00AC: .word REG_JOY_TRANS\n"
    ".Ljoy_send_00B0: .word gJoyBusContext\n"
    ".Ljoy_send_00B4:\n"
    "    ldrh r2, [r5, #0x1c]\n"
    "    mov r1, sp\n"
    "    movs r0, #0x45\n"
    "    strb r0, [r1]\n"
    "    movs r0, #0\n"
    "    strb r0, [r1, #1]\n"
    "    strb r2, [r1, #2]\n"
    "    lsrs r2, r2, #8\n"
    "    strb r2, [r1, #3]\n"
    "    ldr r1, .Ljoy_send_00D4\n"
    "    ldr r0, [sp]\n"
    "    str r0, [r1]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #1\n"
    "    str r0, [r5, #4]\n"
    "    b .Ljoy_send_00EE\n"
    "    .align 2, 0\n"
    ".Ljoy_send_00D4: .word REG_JOY_TRANS\n"
    ".Ljoy_send_00D8:\n"
    "    ldr r0, [r3]\n"
    "    ldr r0, [r0, #4]\n"
    "    cmp r0, #1\n"
    "    bls .Ljoy_send_00EE\n"
    "    cmp r0, #2\n"
    "    bne .Ljoy_send_00EE\n"
    "    bl ResetJoyBusCommandResult\n"
    "    b .Ljoy_send_00EE\n"
    ".Ljoy_send_00EA:\n"
    "    movs r0, #9\n"
    "    b .Ljoy_send_00F0\n"
    ".Ljoy_send_00EE:\n"
    "    movs r0, #0\n"
    ".Ljoy_send_00F0:\n"
    "    add sp, #4\n"
    "    pop {r4, r5}\n"
    "    pop {r1}\n"
    "    bx r1\n"

);


void HandleJoyBusResetSignal(void)
{
    JoyBusCommand * command = gCurrentJoyBusCommand;
    if (command->kind == 1 && command->phase <= 2) {
        (void)REG_JOY_RECV;
        REG_JOY_TRANS = gJoyBusContext->local_code;
        REG_JOYSTAT = 0x20;
        ++command->phase;
    }
}

void FinishJoyBusCommand(u32 result)
{
    gCurrentJoyBusCommand->kind = 0;
    gJoyBusContext->result = result;
}

void ResetJoyBusCommandResult(void)
{
    gCurrentJoyBusCommand->kind = 0;
    gJoyBusContext->result = 0;
}

#if defined(REGION_JP)

void func_080D0A94(u32 result)
{
    gJoyBusContext->handling_suspended = 1;
    FinishJoyBusCommand(result);
    gJoyBusContext->handling_suspended = 0;
}

#elif defined(REGION_US) || defined(REGION_EU) || defined(REGION_DE)

void func_080D0A94(u32 result)
{
    gJoyBusContext->handling_suspended = 1;
    FinishJoyBusCommand(result);
    gJoyBusContext->handling_suspended = 0;
}

#endif

void EnableJoyBusInterrupt(void)
{
    u16 enabled = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_SERIAL;
    REG_IME = enabled;
}

void DisableJoyBusInterrupt(void)
{
    u16 enabled = REG_IME;
    REG_IME = 0;
    REG_IE &= (u16)~INTR_FLAG_SERIAL;
    REG_IF = INTR_FLAG_SERIAL;
    REG_IME = enabled;
}

void ConfigureJoyBusRegisters(u32 reset_serial, u32 set_status_flags)
{
    u16 enabled = REG_IME;
    REG_IME = 0;
    if (reset_serial) {
#if defined(REGION_JP) || defined(REGION_US)
        REG_RCNT = 0x8000;
#elif defined(REGION_EU) || defined(REGION_DE)
        REG_SIOCNT = SIO_MULTI_MODE | SIO_INTR_ENABLE;
        REG_RCNT = 0;
#endif
    }
    REG_RCNT = 0xC000;
    if (set_status_flags == 0)
        REG_JOYSTAT = 0;
    else
        REG_JOYSTAT = 0x30;
    (void)REG_JOY_RECV;
    REG_JOY_TRANS = 0;
    REG_JOYCNT = 0x47;
    REG_IF = INTR_FLAG_SERIAL;
    REG_IME = enabled;
}

void ResetJoyBusCommandQueue(void)
{
    JoyBusContext * context = gJoyBusContext;
    context->read_index = 0;
    context->write_index = 0;
    gCurrentJoyBusCommand = &context->commands[0];
    context->commands[0].kind = 0;
}

void EnqueueJoyBusCommand(JoyBusCommand * command)
{
    JoyBusContext * context = gJoyBusContext;
    context->write_index = (context->write_index + 1) % JOY_BUS_COMMAND_SLOT_COUNT;
    command->phase = 0;
    command->halfword_index = 0;
    context->commands[context->write_index] = *command;
}

void AdvanceJoyBusCommandQueue(void)
{
    JoyBusContext * context = gJoyBusContext;
    if (context->read_index != context->write_index) {
        context->read_index = (context->read_index + 1) % JOY_BUS_COMMAND_SLOT_COUNT;
        gCurrentJoyBusCommand = &context->commands[context->read_index];
    }
}

u32 IsJoyBusCommandQueueEmpty(void)
{
    return gJoyBusContext->read_index == gJoyBusContext->write_index;
}

void ClearJoyBusCommandQueue(void)
{
    JoyBusContext * context = gJoyBusContext;
    context->write_index = (context->read_index + 1) % JOY_BUS_COMMAND_SLOT_COUNT;
    context->commands[context->write_index].kind = 0;
    context->read_index = context->write_index;
    gCurrentJoyBusCommand = &context->commands[context->read_index];
}
