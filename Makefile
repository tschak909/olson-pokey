all: olson.c vbi.s setDeferredVBI.s
	cl65 -t atari -C atari-cart.cfg -oolson.rom --mapfile olson.map olson.c vbi.s setDeferredVBI.s
	cp olson.rom ~/tnfs/
