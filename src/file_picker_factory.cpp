#include <file_picker_factory.h>

#include <stdexcept>

#if defined(FILEPICKER_USE_COCOA)
#include "file_picker_cocoa.h"
std::unique_ptr<FilePicker> FilePickerFactory::createFilePicker() {
    return std::unique_ptr<FilePicker>(new CocoaFilePicker());
}
#elif defined(FILEPICKER_USE_WIN32)
#include "file_picker_win32.h"
std::unique_ptr<FilePicker> FilePickerFactory::createFilePicker() {
    return std::unique_ptr<FilePicker>(new Win32FilePicker());
}
#elif defined(FILEPICKER_USE_ZENITY)
#include "file_picker_zenity.h"
std::unique_ptr<FilePicker> FilePickerFactory::createFilePicker() {
    return std::unique_ptr<FilePicker>(new ZenityFilePicker());
}
#else
std::unique_ptr<FilePicker> FilePickerFactory::createFilePicker() {
    throw std::runtime_error("No file picker implementation available");
}
#endif