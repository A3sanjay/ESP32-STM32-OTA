// Definitions for Flashing Finite State Machine
#pragma once

enum class FLASH_FSM 
{
    IDLE,
    TRIGGER_START,
    CONFIRM_START,
    TRANSMIT,
    COMPLETE
};