#pragma thumb on

// ov012 (window overlay 3) is only a work area: the window code keeps the pointer it returns
static unsigned char s_workArea[0xcc00] __attribute__((aligned(32)));

extern "C" void* ov012_entry()
{
    return s_workArea;
}
