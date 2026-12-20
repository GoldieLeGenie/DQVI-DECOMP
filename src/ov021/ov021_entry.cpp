#pragma thumb on

// ov021 is only a work area: the battle system loads a file into the buffer it returns
static unsigned char s_workArea[0x2800] __attribute__((aligned(32)));

extern "C" void* ov021_entry()
{
    return s_workArea;
}
