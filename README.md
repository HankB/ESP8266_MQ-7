# ESP8266 MQ-7 reader and reporter

Manage the MQ-7 sensor and report the readings.

## AI/LLM warning

I'm producing this with the assistance of ChatGPT. Be warned.

Detailed description to come.

## Plan

* 2026-11-30 Incorporate WiFi, MQTT and NTP in order to publish readings to an MQTT broker.
* 2026-11-29 Initial code structure and read an analog input. Report the values to the serial console.

## Status

* 2026-11-30 Connect to, drive and read from an actual MQ-7. Still reporting to the console only.
* 2026-11-30 Resistor divider adjusted and input calibrated.
* 2026-11-29 process reads floating analog input at 20 (and reports to serial output.)

## Process

`IDF_PATH` previously defined in my `.profile` (on Debian Linux.)

I was running into issues with a somewhat dated Espressif install so I reinstalled from scratch following instructions at <https://docs.espressif.com/projects/esp8266-rtos-sdk/en/latest/get-started/index.html>. This involves two steps: Installing the tool chain and then installing the SDK. I had performed these steps previously so the env var `IDF_PATH` was already provided and my path already included `/home/hbarta/esp/xtensa-lx106-elf/bin`. (This is on Debian Stable.) It was necessary to install an older package for `setuptools` as suggested by ChatGPT.

I confirmed the new installation by building and running the `hello_world` example. This exqample also becomes the starting point for this project.

One time initialization:

Download the toolchain from the link at <https://docs.espressif.com/projects/esp8266-rtos-sdk/en/latest/get-started/linux-setup.html#toolchain-setup>, <https://dl.espressif.com/dl/xtensa-lx106-elf-gcc8_4_0-esp-2020r3-linux-amd64.tar.gz> as of 2026-11-29.

```text
cd ~/esp
rm -rf ESP8266_RTOS_SDK xtensa-lx106-elf # remove previous versions
tar -xzf ~/Downloads/xtensa-lx106-elf-gcc8_4_0-esp-2020r3-linux-amd64.tar.gz
# add to $PATH and add $IDF_PATH var if not already done.
git clone --recursive https://github.com/espressif/ESP8266_RTOS_SDK.git
python -m venv venv
source venv/bin/activate
python -m pip install -r $IDF_PATH/requirements.txt
python -m pip install "setuptools==69.5.1"
python -c "import pkg_resources; print(pkg_resources.__file__)"
```

Now would be a good time to build the `hello_world` project to insure that everything is working as desired.

NB: `~/Programming/ESP8266` is where I put ESP8266 projects. Choose your own directory as per your perfernece.

```
cd ~/Programming/ESP8266
git clone git@github.com:HankB/ESP8266_MQ-7.git # for me, owner of the repo.
cp -r $IDF_PATH/examples/get-started/hello_world/* ESP8266_MQ-7/
cd ESP8266_MQ-7
make menuconfig # save and exit
make flash
make monitor # and confirm hello_world operation.
```

The user will not copy the hello_world project, I put that here to document *my* starting point.

Each time I return to this project:

```text
cd ~/Programming/ESP8266/ESP8266_MQ-7
source ~/esp/venv/bin/activate
# Go to town!
make menuconfig
make flash
make monitor
```

## test notes

Analog input:
A0 to ground: Reports 18-20
A0 to resistor divider reading 0.46V reads 185-186

ChatGPT provided a note:

> In menuconfig, verify Component config -> PHY -> vdd33_const is set to a value less than 255 (such as the default 33) so ADC_READ_TOUT_MODE reads the external TOUT pin rather than system VDD33.

Resistor divider is now a 10K and 15K. With 5.0V on the hign end, it produces 2.0V on the divider. ChatGPT provides the following comments on calibration:

* At raw = 18: (18 - 18) * 2.806 = 0 mV
* At raw = 730: (730 - 18) * 2.806 = 1997.87 mV (1997 mV as int)
* At raw = 732: (732 - 18) * 2.806 = 2003.48 mV (2003 mV as int)

Typical readings from the code are (grouund and 2.0V):

```text
I (6742) adc_test: raw: 18 | est: 0 mV
I (7242) adc_test: raw: 19 | est: 2 mV
I (7742) adc_test: raw: 19 | est: 2 mV
I (8242) adc_test: raw: 19 | est: 2 mV
I (8742) adc_test: raw: 19 | est: 2 mV
I (9242) adc_test: raw: 732 | est: 2003 mV
I (9742) adc_test: raw: 733 | est: 2006 mV
I (10243) adc_test: raw: 734 | est: 2009 mV
I (10743) adc_test: raw: 732 | est: 2003 mV
I (11243) adc_test: raw: 732 | est: 2003 mV
```
