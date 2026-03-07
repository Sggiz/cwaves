
run:
	cmake --build _build/ \
		&& _build/main

clear:
	rm -rf _build/

.PHONY: run clear


install-portaudio:
	git clone https://github.com/PortAudio/portaudio
	mkdir portaudio/build/
	cd portaudio/build/ \
		&& cmake ../ -G "Unix Makefiles" -DCMAKE_INSTALL_PREFIX=../install \
		&& make
		# && make install
.PHONY: install-portaudio

uninstall-portaudio:
	rm -rf portaudio/
.PHONY: uninstall-portaudio

install-portaudio:
	git clone
.PHONY: install-portaudio

uninstall-portaudio:
	rm -rf portaudio
.PHONY: uninstall-portaudio
