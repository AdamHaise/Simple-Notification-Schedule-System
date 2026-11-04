# Simple-Notification-Schedule-System
A basic way to schedule notifications in linux.

### Required Programs
- gcc
- GNU Make
- notify-send 

### How to build
Run the following commands to compile release build.

1)
```
make unit-test
```

If the unit test finished without an error then you can continue.

2)
```
sudo make release
```
Note: 
- reason for sudo
    - cleans previous builds in the /usr/local/bin directory
    - builds the main snss binary to the /usr/local/bin directory
    - creates a new directory in /usr/local/bin called snssDaemonStarter
    - builds the snssDaemon binary in the snssDaemonStarter directory

To list all make options run the following.
```
make help
```

### How to use
Format:

snss t=hour:minute 'A notification subject' 'A notification body'

or

snss t=hour:minute 'A notification subject'

or

snss t=+minute(s) 'A notification subject' 'A notification body'

or

snss t=+minute(s) 'A notification subject'

Examples:
```
snss t=16:00 'tea alert' 'your tea is done brewing!!!'
```

```
snss t=5:00 'tea is done!!!'
```

```
snss t=+30 'oven alert' 'check the food in the oven!!!'
```

```
snss t=+5 'food is done!!!'
```

Note: that you have to use 24hr time

### What I would do if I made this again
I would create a bash script that both parses/sanitizes the user input and schedules the notify-send message with the "at" program.
