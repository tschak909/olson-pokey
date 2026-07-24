all: olson.c vbi.s setDeferredVBI.s
	cl65 -t atari -C atari-cart.cfg -oolson.rom olson.c vbi.s setDeferredVBI.s
	cp olson.rom ~/tnfs/
