#include <iostream>
#include <libusb.h>
#include <sstream>
#include <string>

using namespace std;

class PicomotorController
{
private:
    libusb_device **devs;
    libusb_context *ctx = NULL;
    libusb_device_handle *dev_handle;

public:
    void SendMovementCommand();
    void connect();
    void singleStep(int direction);
    void move(int step_count, int direction);
    void moveIndefinitely(int direction);
    void stop();
    void setFrequency(int frequency);
    ~PicomotorController();
};