all: data70.scf

install:
	mkfontdir
	xset fp rehash

.SUFFIXES: .pcf .scf .snf .bdf

.bdf:
	xbmtobdf -name $< $</*.xbm > $*.bdf

.bdf.scf:
	bdftosnf < $< | compress - > $*.scf

.bdf.snf:
	bdftosnf < $< > $*.snf

.bdf.pcf:
	bdftopcf $< -o $*.pcf
