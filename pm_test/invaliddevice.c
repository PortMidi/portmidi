/* invaliddevice.c -- out-of-range device IDs must be rejected, not crash
 *
 * Pm_OpenInput() and Pm_OpenOutput() should return pmInvalidDeviceId
 * for device IDs below 0 or at/above the number of devices.
 */

#include "portmidi.h"
#include "stdio.h"

static int check(PmError err, const char *what, int id)
{
    int ok = (err == pmInvalidDeviceId);
    printf("%s(id=%d) returned %d, expected pmInvalidDeviceId (%d): %s\n",
           what, id, (int)err, (int)pmInvalidDeviceId, ok ? "ok" : "FAIL");
    return ok;
}

int main(void)
{
    PortMidiStream *stream = NULL;
    int count = Pm_CountDevices();
    int failures = 0;

    failures += !check(Pm_OpenInput(&stream, -1, NULL, 512, NULL, NULL),
                       "Pm_OpenInput", -1);
    failures += !check(Pm_OpenInput(&stream, count, NULL, 512, NULL, NULL),
                       "Pm_OpenInput", count);
    failures += !check(Pm_OpenInput(&stream, 100000, NULL, 512, NULL, NULL),
                       "Pm_OpenInput", 100000);
    failures += !check(Pm_OpenOutput(&stream, -1, NULL, 512, NULL, NULL, 0),
                       "Pm_OpenOutput", -1);
    failures += !check(Pm_OpenOutput(&stream, count, NULL, 512, NULL, NULL, 0),
                       "Pm_OpenOutput", count);
    failures += !check(Pm_OpenOutput(&stream, 100000, NULL, 512, NULL, NULL, 0),
                       "Pm_OpenOutput", 100000);

    if (stream) Pm_Close(stream);
    Pm_Terminate();
    printf(failures ? "%d test(s) failed\n" : "all tests passed\n", failures);
    return failures ? 1 : 0;
}
