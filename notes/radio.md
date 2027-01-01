# How to bind to bind an RP3 to an TX16S MkII

1. Make sure that you have the external Radiomaster Ranger Micro plugged into the controller
2. Open Radio Settings -> Hardware -> Internal RF: Turn it OFF
3. Create a new model (or reuse one).
4. Model settings -> Model Setup -> Internal RF (OFF) + External RF (CRSF)
5. Unplug the RP3 3 times until it double blinks.
6. Radio Settings -> Tools -> ExpressLRS -> Bind
7. RP3 light should be solid

# How to put RP3 antenna in inverted SBUS

1. Power cycle the RP3 antenna 3 times.
2. Wait 60 seconds for the antenna to flash rapidly and enter wifi mode.
3. Connect to the ExpressLRS_RX_XXXX wifi network using password `expresslrs`
4. Model -> Protocol -> Inverted SBUS

# How to receive data from RP3 antenna

1. Make sure your are bound and that the RP3 light is solid.
2. Make sure that the RP3 antenna is in inverted SBUS.
3. Read the data using sbus library.

# How to zero out stick drift

1. Turn on the TX16S controller
2. Press the SYS button
3. Go to the HARDWARE tab
4. Press Inputs -> Calibration
5. Go throught the calibration phase and return to the main screen
6. Make sure that at rest. The sticks are at 0%. Repeat if needed.

# How to set a switch or joystick to a specific channel

**NOT ALL THE SWITCHES ARE AUTOMATICALLY ASSIGNED TO A CHANNEL!!**

Only the joysticks are mapped to channel 1 to 4.

*These mappings are PER model setting.* Creating a new model resets the mappings.

To map all channels:
1. Press the MDL button
2. Go to the Mixes Tab
3. Use the scroll wheel to select a specific channel
4. Select the "Source" parameter.
5. Press the switch that you want to select (or just scroll to it).
6. Return to the main menu for it to take effect.
7. You should see the percentage of your switch appear on the model screen channel outputs.

# Previously seen issues

### RP3 Antenna goes directly to a solid red light when applied power.

The antenna is probably fried. If you tried to bind the antenna and its still solid light and not binding.
It may be freid.

Solution: Use a new RP3 antenna. Make sure that you always setup the new antenna with inverted SBUS steps.

### Switches not sending values / not showing values on the screen.

Either the switch is not set. Or it is broken.

**Check that the switch is not broken**:
1. Press the SYS button
2. Navigate to HARDWARE tab
3. Scroll to Debug -> Press Keys
4. Press the switches to see if they work.

**Check that the switches are mapped to the right channels**:

Follow the [How to set a switch procedure](#How_to_set_a_switch_or_joystick_to_a_specific_channel)

### Radio bound but not reading any values

The reading values are all 0. The radio is never returning OK.

- Make sure to follow the procedure to make the radio set to inverted sbus

### Radio not readig channels 12-16

Make sure that the switches are showing values on the screen, if not, then see previous answers.

By default, the TX16s radio controller only sends 12 Channels instead of 16. You have to change the controller settings to make it use 16.

  - Press SYS Button 
  - Go to ExpressLRS Script
  - Set the packet rate to 100Hz Full
  - You should see the mode change from 12ch to 16ch/2


### Resouces

- [RP3 Quick Start](./resources/RP3_Quick_Start_Guide.pdf)
- [TX16S MKII Guide](TX16SMKII_2.0.pdf)
- [Switches not working](https://www.youtube.com/watch?v=VzAZnXroBao)
