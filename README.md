This is a magnetic pulse generator for kinetic art projects.  This is version 1 of the board, created for my Resonance physics demonstrator and toy, 
plus kinetic art and a game.  The project video is at https://youtu.be/5Chr4owbBQs
3D print files are linked in the video description.

This circuit takes 5V from the USB connected to the nano and uses a simple DC to DC converter board to provide a 25 V supply.
The coil driver circuit stores a charge in a large capacitor, trickle charged from the 25 V supply.  The arduino can
fire the coil by turning on the power MOSFET for just 0.008 of a second, allowing a theoretical 6.2 Amp pulse
through the coil.  

The software is tuned for my Resonance project, and I've heavily commented it.  I wrote this by the way, I don't use
A.I. to code.  (I'd rather learn stuff, heh).  There is an IRQ routine that runs 1000x per second that handles the firing of
the coil.  When I set the pulse variable to a value in milliseconds for the pulse, the IRQ routine takes care of it for me.

This arrangement should be able to fire the coil multiple times per second, needing only about 0.1 seconds between pulses for the
cap to recharge.

There are several I/O pins unused on the nano, it should be easy to add things like hall effect sensors to the project.

There is an optional LED strobe in the schematic.  It uses a similar idea to the coil circuit, with a storage cap to fire
the LED bright and short, along with the magnetic pulse.  This can be a useful tool for tuning things in your project,
allowing you to see where an object is when the pulse fires.  It may also be useful for visual enhancement of your piece.

I am working on version 2 of this project.  I will be breaking the coil driver out onto a separate board and include a version
with a reversing relay to allow the arduino to control the polarity of the magnetic pulse as well.  With a separate driver board
I improve the flexibility of the project.  I'll put multiple pin headers on the controller board for up to 4 coils and 4
hall effect sensors.  The board should have no trouble firing multiple coils, as long as each one has at least 0.1 seconds to 
recharge for the next pulse.  The sensor inputs will go to analog pins to accomodate the 49E analog sensor. If using the 
A3144 switch type sensor, you still read the analog pin and just look for a threshold.

Parts list is in a separate file.  One note, I used a power MOSFET I had on hand, but just about any N-channel power MOSFET 
should work, it just needs to handle short ~6 amp pulses.  The duty cycle is so short it barely gets warm so no heat
sink is required.
