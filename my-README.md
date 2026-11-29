# ESP8266 MQ-7 reader and reporter

Manage the MQ-7 sensor and report the readings.

Detailed description to come.

## Plan

* 2026-11-29 Initial code structure and read an analog input. Report the values to the serial console.



## Process

```text
cd ~/esp/ESP8266_RTOS_SDK
git pull # update toolchain
cd ~/Programming/ESP8266
git clone git@github.com:HankB/ESP8266_MQ-7.git # for me, owner of the repo.
p -r $IDF_PATH/examples/get-started/hello_world ESP8266_MQ
cd ESP8266_MQ-7

