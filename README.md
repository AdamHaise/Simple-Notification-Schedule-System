# Simple-Notification-Schedule-System
A basic basic way to schedule notifications in linux.

### Prerequisites

### How to compile
Run the following command to compile release build.
```
make
```

### How to use
Format:
```
snss <hour:minute> "A notification subject" "A notification body"

or

snss <hour:minute> "A notification subject"
```

Examples:
```
snss 16:00 "tea alert" "your tea is done brewing!!!"
```

```
snss 5:00 "tea is done!!!"
```

Note: that you have to use 24hr time

### What I would change if I made this again

