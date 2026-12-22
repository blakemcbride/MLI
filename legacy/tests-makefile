# Test ML/I
# This makefile uses dmake syntax, and requires
# the UNIX or GNU "diff", "rm", and "cp" utilities.
#
# You can get spurious differences if:
#
# 1) There are extra spaces at the ends of lines, or extra
#    lines at the end of the .ml1 files. This can easily happen
#    if you edit the files.
#
# 2) The line endings coming out of the ML/I processor
#    differ from the the result line endings. Normally,
#    ML/I output line endings are the native line endings
#    for the machine on which the processor is running,
#    regardless of the input file line endings. One possible
#    exception is a gcc compiled ML/I running under Cygwin
#    on Windows, where the default file mode used by
#    Cygwin is binary instead of text. This choice
#    is an installation option for Cygwin, and it may
#    vary by file system (mount point).
#
#    For portability, the test results should remain
#    with UNIX (LF only) line endings, and the tested
#    processor should be run with the binary output
#    option (-bo).


ML1 *= ../ML1.exe -bo

all:	escalate skipins alter s errors macrotim names \
	overflow override structur

%:	%.ml1
	-$(ML1) sets18.ml1 $< -o $@.out -d $@.err
	-diff -a results/$@.out $@.out
	-diff -a -i -b results/$@.err $@.err

setresults:
	cp *.out results
	cp *.err results
	
clean:
	rm *.out *.err
	