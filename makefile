

build:
	mkdir -p _build/
	cmake -B _build/ && \
	cmake --build _build/

run:
	cmake --build _build/ && \
	_build/main

clear:
	rm -rf _build/

.PHONY: run clear




install-ftxui:
	git clone https://github.com/ArthurSonzogni/FTXUI.git
	cd FTXUI \
		&& cmake -S . -B build -DFTXUI_ENABLE_INSTALL=ON \
		&& cmake --build build -j \
		&& sudo cmake --install build
.PHONY: install-ftxui

uninstall-ftxui:
	rm -rf FTXUI/
.PHONY: uninstall-ftxui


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

