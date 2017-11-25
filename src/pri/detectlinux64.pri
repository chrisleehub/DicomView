

linux* {
    HARDWARE_PLATFORM = $$system(uname -m)
    contains( HARDWARE_PLATFORM, x86_64 ) {
        CONFIG += linux_x86_64
}
}
