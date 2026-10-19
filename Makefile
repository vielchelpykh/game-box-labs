delete-dir:
	@rm -rf build

build:
	@mkdir build && \
	cd build && \
	cmake .. && \
	cmake --build .

build-tests:
	@mkdir build && \
	cd build && \
	cmake -DBUILD_TESTS=ON .. && \
	cmake --build .

build-CLI:
	@mkdir build && \
	cd build && \
	cmake -DCLI=ON .. && \
	cmake --build .

build-tests-CLI:
	@mkdir build && \
	cd build && \
	cmake -DCLI=ON -DBUILD_TESTS=ON .. && \
	cmake --build .

create-doc:
	doxygen Doxyfile

run:
	@cd build && \
	./main
