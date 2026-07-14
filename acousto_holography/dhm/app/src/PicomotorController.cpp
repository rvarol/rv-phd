#include "PicomotorController.hpp"

void PicomotorController::connect() {
    int r;
    ssize_t cnt;

    r = libusb_init(&ctx);
    libusb_set_debug(ctx, 3);
    cnt = libusb_get_device_list(ctx, &devs);

    dev_handle = libusb_open_device_with_vid_pid(ctx, 4173, 16384);

    if (dev_handle == NULL)
        cout << "Cannot open device" << endl;
}

void PicomotorController::singleStep(int direction) {
    int r;

    if (direction >= 0) {
        int actual = -1;
        unsigned char *data = (unsigned char*)"1PR1\r";

        r = libusb_claim_interface(dev_handle, 0);
        r = libusb_bulk_transfer(dev_handle, (2 | LIBUSB_ENDPOINT_OUT), data, 5, &actual, 0);

        if (r != 0 || actual != 5)
            cout << "Writing not successful!" << endl;

        r = libusb_release_interface(dev_handle, 0);
    } else {
        int actual = -1;
        unsigned char *data = (unsigned char*)"1PR-1\r";

        r = libusb_claim_interface(dev_handle, 0);
        r = libusb_bulk_transfer(dev_handle, (2 | LIBUSB_ENDPOINT_OUT), data, 6, &actual, 0);

        if (r != 0 || actual != 6)
            cout << "Writing not successful!" << endl;

        r = libusb_release_interface(dev_handle, 0);
    }

    std::cout << "Moved it!\n";
}

PicomotorController::~PicomotorController() {
    libusb_free_device_list(devs, 1);
    libusb_close(dev_handle);
    libusb_exit(ctx);
}

void PicomotorController::SendMovementCommand() {
}

void PicomotorController::move(int step_count, int direction)
{
    char buffer [50];
    int n;

    if (direction >= 0) {
        n = sprintf (buffer, "1PR%d\r", step_count);
    } else {
        n = sprintf (buffer, "1PR-%d\r", step_count);
    }

    unsigned char* ubuffer;
    ubuffer = reinterpret_cast<unsigned char*>(buffer);

    int r, actual = -1;
    r = libusb_claim_interface(dev_handle, 0);
    r = libusb_bulk_transfer(dev_handle, (2 | LIBUSB_ENDPOINT_OUT), ubuffer, n, &actual, 0);
    r = libusb_release_interface(dev_handle, 0);
}

void PicomotorController::setFrequency(int frequency)
{
    char buffer [50];
    int n;

    n = sprintf (buffer, "1VA%d\r", frequency);

    unsigned char* ubuffer;
    ubuffer = reinterpret_cast<unsigned char*>(buffer);
    
    int r, actual = -1;
    r = libusb_claim_interface(dev_handle, 0);
    r = libusb_bulk_transfer(dev_handle, (2 | LIBUSB_ENDPOINT_OUT), ubuffer, n, &actual, 0);
    r = libusb_release_interface(dev_handle, 0);
}

void PicomotorController::stop()
{
    char buffer [50];
    int n;

    n = sprintf (buffer, "ST%d\r");

    unsigned char* ubuffer;
    ubuffer = reinterpret_cast<unsigned char*>(buffer);
    
    int r, actual = -1;
    r = libusb_claim_interface(dev_handle, 0);
    r = libusb_bulk_transfer(dev_handle, (2 | LIBUSB_ENDPOINT_OUT), ubuffer, n, &actual, 0);
    r = libusb_release_interface(dev_handle, 0);
}

void PicomotorController::moveIndefinitely(int direction)
{
    char buffer [50];
    int n;

    if (direction >= 0) {
        n = sprintf (buffer, "1MV+\r");
    } else {
        n = sprintf (buffer, "1MV-\r");
    }

    unsigned char* ubuffer;
    ubuffer = reinterpret_cast<unsigned char*>(buffer);

    int r, actual = -1;
    r = libusb_claim_interface(dev_handle, 0);
    r = libusb_bulk_transfer(dev_handle, (2 | LIBUSB_ENDPOINT_OUT), ubuffer, n, &actual, 0);
    r = libusb_release_interface(dev_handle, 0);
}