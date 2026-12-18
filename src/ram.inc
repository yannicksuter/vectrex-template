; Your variables. The cartridge is ROM, so everything that changes lives here.
;
; $C880 to $CBEA is free, 874 bytes. The stack starts at the top and grows down,
; so leave some room there. RAM is not cleared for you: set every variable before
; you read it.

        org     $C880

ship_y          rmb     1       ; -128 bottom .. 127 top
ship_x          rmb     1       ; -128 left .. 127 right
