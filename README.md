# CrawlGuard_Infant-Safety-and-Hazard-Prevention
An Arduino UNO-based infant safety monitoring system designed to detect an infant near hazardous areas such as kitchens and balconies and provide alerts using an automatic barrier, LED, and buzzer.

**Design Approach**

The system uses two independent monitoring units, each installed near a hazardous-area entrance. Each unit consists of a lower ultrasonic sensor mounted on a scanning servo to detect an infant over a wider area, an upper fixed ultrasonic sensor to detect an adult, and a PIR sensor for supplementary movement detection. If the lower sensor detects an object within the specified range while the upper sensor does not, the system identifies a possible infant presence and activates the barrier, LED, and buzzer. The alarm remains active until the reset button is pressed.

**System Components**

The system consists of an Arduino UNO, four HC-SR04 ultrasonic sensors, two PIR sensors, four SG90 servo motors, two LEDs, two buzzers, and a common reset push button. The scanning servo helps the lower ultrasonic sensor monitor a wider area, while the barrier servo rotates a lightweight barrier by 90° when a possible infant presence is detected.

**Working Principle**

The system operates under three conditions: lower sensor detection only – possible infant presence detected and alert activated; both lower and upper sensors detect – adult or infant accompanied by an adult, no alert activated; neither sensor detects – normal condition. The PIR sensor provides supplementary movement information and helps vary the buzzer alert.
