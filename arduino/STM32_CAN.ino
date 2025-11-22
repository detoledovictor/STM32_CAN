#include "SysManager.h"
#include "ChannelManager.h"

SysManager sys(200);
ChannelManager channels;

static bool done = false;

void setup() {
    sys.begin();
    if (!sys.isAlive()) return;
}

void loop() {
    sys.process();
    channels.process();
    if (!sys.isAlive()) return;
    
    // Seu código normal... 
    if (!done) {
        channels.set(1, ON, 2000);   // liga por 2s
        HAL_Delay(2500);                 // deixa timeout expirar
        channels.set(1, OFF, 2000);  // desliga por 2s
        HAL_Delay(2500);
        //done = true;
    }

}


