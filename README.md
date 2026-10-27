# Simple-Notification-Schedule-System
A basic basic way to schedule notifications in linux.

### Prerequisites
- gcc
- GNU Make
- notify-send 

### How to compile
Run the following command to compile release build.
```
sudo make release
```
Note: this removes any already existing build and makes a new build of the two binaries in the /usr/local/bin/ directory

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

### What I would change if I made this again

