
                            The ML1 macro processor
                                       
   ML/I is an ancient (and very good) general purpose macro processor.
   Originally written in DEC PDP7 assembly language by [1]Peter J. Brown
   of the University Mathematical Laboratory, Cambridge, England (now
   Professor of Computer Science at the university of Kent.) Its
   "machine-independent logic" was then re-written in "L", a special
   purpose language. ML/I was thus made easily portable by writing ML/I
   macros to translate L to some target language, and by writing by hand
   a very simple run-time supporting L: the "machine-dependent logic".
   
   ML/I was widely ported in the 1970's, but is now all but forgotten. It
   deserves to be more widely known, because:
    1. It is a historically significant advance in macro-processing, and
       in code portability.
    2. It is still one of the most advanced macro-processors in
       existence. It is much superior to M4; it can be a useful
       alternative to other text processing tools such as awk or perl,
       especially when constructions that span more than one line or
       nested constructions need to be recognized, or comments and
       strings need to be processed. It is an ideal pre-processor for
       text formats such as HTML or XML.
    3. It is an example of how much can be done with very little computer
       resources. The original implementation had a code size of 3000
       18-bit words. It could do quite significant work on a 4096 word
       machine.
    4. Its documentation is outstanding in its clarity, precision and
       usefulness. Instead of making something which is actually simple
       appear to be incredibly complex (like much that passes for
       advanced technology today,) it makes something quite complex,
       appear to be incredibly simple.
       
                             Main features of ML/I
                                       
How ML/I processes text, simplified

   ML/I processes input text by scanning for macro constructions stored
   in its environment. Constructions are recognized by their opening
   delimiter, which can consist of one or more indivisible sequences of
   characters or atoms. Text that does not occur within a macro construct
   is copied to the output.
   
   Once a construction is recognized, ML/I scans succeeding text for
   further delimiters, until it reaches a closing delimiter. At this
   point, a macro call has been recognized, and its delimiters and
   arguments have been enumerated. Each parsed argument may of course
   contain further macro constructions, and such parsing of nested
   constructs will consume delimiters that would otherwise be recognized
   as delimiters of an outer construction.
   
   The recognized macro is now evaluated, and the result of this
   evaluation is sent to the output, replacing the text of the call.
   Unlike some other macro-processors, ML/I does not re-scan the result
   of a macro evaluation. To evaluate the macro, ML/I adds the
   unevaluated macro arguments and delimiters to its environment, and the
   commences scanning the replacement text which is associated with the
   recognized macro. The scanning process of the replacement text is
   identical to the scanning process of the original source text, but it
   takes place in the context of a changed environment, so that the
   replacement text has access to the arguments and delimiters of the
   invoked macro.
   
   At any point in a scan, the environment can be augmented with further
   macro definitions, and these immediately affect the evaluation of
   subsequent text. Macro arguments are not evaluated until they are
   inserted into the replacement text; therefore a macro can control the
   environment under which its arguments are evaluated, and can even
   avoid evaluating one or more of its arguments altogether.
   
Sample macro definitions

   Hello World.
          MCINS ?.
          MCDEF SL NL AS Hello ?A1. World!
          
          
          With the definitions above, ML/I replaces input text:
          beautiful
          scary
          silly
          
          
          with
          Hello beautiful World!
          Hello scary World!
          Hello silly World!
          
          
   Pascal to C.
          MCSKIP M, <WITH< >WITH> nestable literal brackets: <<quoted tex
          t>> -> quoted text
          MCSKIP T,``             non-nesting macro-time quotes: `quoted
          text` -> quoted text
          MCSKIP MDT,{}           Pascal comments: {comment} -> {comment}
          MCSKIP DT,''            Pascal strings: 'text' -> 'text'
          MCINS ?.                Syntax to insert macro argument n is ?A
          n.
          MCDEF <<INTEGER>> AS <<`int`>>         INTEGER -> int
          MCDEF <<VAR : ;>> AS <<?A2. ?A1.;>>    VAR a,b,c: INTEGER; -> i
          nt a,b,c;
          MCDEF <<BEGIN END>> AS <<`{`?A1.`}`>>  BEGIN ...END -> {...}
          MCDEF << : WITH = >> AS <<`=`>>        :=  ->  =
          MCDEF `=` AS <<`==`>>                  =  ->  ==
          MCDEF `AND` AS <<`&`>>                 AND -> &&
          MCDEF `OR` AS <<`||`>>                 OR -> ||
          MCDEF <<IF THEN>> AS <<`if ( `?A1.` )`>>  IF ... THEN  -> if (
          ... )
          MCDEF <<ELSE>> AS <<`; else`>>            ELSE -> ; else
          
          
Types of macro constructs

   ML/I offers the following macro facilities:
   
   Macros
          
          + have opening and closing delimiters, and arbitrary interior
            delimiter syntax, following a regular grammar.
          + Arguments are referred to by number, and
          + are unevaluated at the time of the call, and most often
            evaluated at the point of insertion into replacement text.
          + Delimiters are referred to by number, and can be examined and
            inserted in the replacement text.
          + Built in operation macros define new constructs, perform
            assignments of integer expressions, and perform conditional
            go tos within a text.
            
   Skips
          
          + have unrestricted delimiter structure like macros, but unlike
            macros,
          + have a predefined replacement text consisting of nothing,
            text (all arguments and interior delimiters concatenated,)
            delimiters only, or delimiters and text.
          + Macros are never recognized within skips, but nested skips
            are recognized within matched skips.
          + Skips are useful for processing comments and other inactive
            source text.
            
   Inserts
          
          + have only opening and closing delimiters,
          + are used to insert macro arguments, delimiters, (invisible)
            jump labels and evaluated arithmetic expressions into
            replacement text, and
          + can determine whether inserted arguments
               o are evaluated or not, and
               o if evaluated, whether in the context of the dynamic
                 naming scope, (environment as it exists at the point of
                 insertion,) or the lexical naming scope (environment as
                 it exists at the point where an argument was scanned;)
               o have (unevaluated) leading and trailing spaces removed.
            
   Warning markers:
          
          + consist of one delimiter (possibly with multiple atoms) only.
          + In warning mode, macro calls are recognized only if preceded
            by a warning marker.
          + Multiple warning markers can be defined, and
          + Warning markers and warning mode are a part of the evaluation
            environment, so that local warnings can be defines, and
            warning mode can be invoked or revoked in local contexts.
          + Skips are recognized regardless of warning mode.
            
   Stops:
          
          + consist of one delimiter only;
          + can occur legally only outside of a construction, thus
          + are used exclusively to stop runaway unclosed macro
            constructions.
            
   Exclusive namespace:
          ML/I uses no reserved words in a context where such words must
          conflict with names occurring in the subject text.
          
          + There are just 20 built-in operation macro names. These names
            are all in upper case, and begin with "MC". All these names
            can be hidden from subject text by defining a global warning
            marker that does not occur in the subject text.
          + Builtin delimiters of operation macros can have their
            spelling changed. This would be for convenience only, because
            the contexts where builtin delimiters are recognized are
            strictly distinguishable from subject text.
          + There are no built-in quoting conventions. Instead, each
            macro process must define one or more skips that function as
            quotes appropriate to the context of the process.
          + There is no built-in syntax for inserts. Each macro process
            must define inserts suited to the process.
            
                       Parzival's implementation of ML/I
                                       
   Parzival's implementation is a strict implementation of ML/I version
   AIE, of August 1971. The support permits an arbitrary number of input
   files (which may be re-processed several times), and up to 32 output
   files, which may be selected in parallel. For full details, see [2]the
   man page.
   
   ML/I was originally designed to operate as a stand-alone program on an
   8K word PDP-7. It therefore expects nothing more from its environment
   than the delivery of input files, and the receipt of output files.
   Users who are used to programs that are capable of interacting with a
   rich host environment may find the ML/I program a bit spartan.
   Nevertheless it works very well and is very useful in this "classic"
   form.
   
   In the future, I would like to create an enhanced version of ML/I that
   recognizes more of its host environment. In particular, access to
   command line arguments, environment variables and external processors.
   One approach I am considering for doing this, is to embed ML/I within
   Python so that Python scripts can call on ML/I macro processing, and
   the macro processes can access the Python run-time environment to
   store and retrieve information and to perform computational tasks not
   suited to ML/I.
   
                                   Download
                                       
   This distribution requires a POSIX or Win32 environment.
   
   [3]Zipfile containing Win32 executable.
          Unzip into a directory of your choice, RTFM ([4]"man" page and
          [5]User's Manual,) and enjoy this classic.
          
   [6]Zipfile containing source code
          To develop you will need an ANSI C compiler and a make utility.
          This version has compiled and run on Windows 2000 with
          Microsoft Visual C 6.0, gcc with Cygwin, and lcc. It has also
          compiled and run with gcc under SuSe Linux 7.0.
          
Contents of the source distribution

   On Win32, the source distribution must be unpacked on a file system
   that supports long file names. Although this implementation is
   prepared on a PC, all the text files in the zip archives are in UNIX
   (line-feed only) text format. If you have an incapable editor on a
   Windows OS/2, MAC or DOS system, you may have to do something to cope
   with this. I suggest getting a capable editor such as MED, or TexTpad.
   All the C compilers I have encountered, and ML/I itself will cope with
   the UNIX line endings.
   
   COPYRIGHT
          Copyright notice for this software.
          
   LICENSE
          The text of the GNU General Public License (GNU GPL). ML/I is
          free software distributed under the terms of the [7]GNU GPL.
          
   ML1.html
          This file
          
   doc
          directory of documentation. Contains:
          
        [8]ml1.html
                A man-style page describing this implementation and how
                to use it.
                
        [9]TheMLIMacroProcessor.html
                A overview of ML/I by P. J. Brown.
                
        [10]UserMan.html
                The ML/I User's manual, definitive description of the
                implementation-independent features of ML/I, by P. J.
                Brown. The User's Manual actually documents an earlier
                version of ML/I than the current implementation. The
                chief difference is that the initially defined closing
                delimiter for built-in operation macros is newline
                instead of the earlier semicolon, and the earlier version
                did not have stop markers.
                
        html.ml1
                ML/I macros for preparing HTML documentation from .mhtml
                files.
                
        <file>.mhtml
                source files for html documentation. The command to
                prepare some file is
                ml1 html.ml1 file.mhtml -o file.html
                
   L
          directory for program source code of ML/I. Contains:
          
        miLogic.l
                Machine independent program code of ML/I, written in "L".
                
        miData.l
                Machine independent data declarations of ML/I, written i
                "L".
                
        Lmap.ml1
                ML/I macro definitions that translate L to ANSI C. All
                you need is a working ML/I implementation, which you can
                get by compiling the files below.
                
        miLogic.c
                pre-translated miLogic.l
                
        miData.h
                pre-translated miData.l
                
        ml1.c
                C main program and for run-time support of miLogic.c
                
        ml1.h
                C header file for run-time support of miLogic.c
                
        makefile, gnu-makefile, n-makefile
                Makefiles for dmake, GNU make, Microsoft nmake. If
                changes are made to the L sources, the makefiles will
                invoke a "bootstrap" ML/I processor to perform the
                translation, otherwise the existing C sources are
                compiled by Microsoft C (cl), GNU C (gcc), or Jacob
                Navia's C compiler for Win32 (lcc).
                If you don't have a bootstrap ML/I, processor, refrain
                from altering the L files until you have compiled ML/I
                from the C source code provided. Then copy that
                executable to a separate location, which is the bootstrap
                processor referenced in the makefiles.
                
        dmake2nmake.ml1
                macros to translate makefile to Microsoft nmake syntax.
                The makefile itself contains ML/I macro definitions to
                translate itself to GNU make syntax.
                
        tests
                directory containing a small test suite. Contains:
                
              makefile
                      makefile to perform the tests.
                      
              <test>.ml1
                      test macro definition files
                      
              results
                      directory containing test reference results.
                      
                                    Contact
                                       
   To report bugs or to give feedback, contact [11]Parzival.
     _________________________________________________________________
   
   This document validates as HTML 4.01 Strict This document uses a
   validated CSS style-sheet
   
   According to [12]Web Counter, you are visitor Visit count

References

   1. http://www.cs.ukc.ac.uk/people/staff/pjb/
   2. http://members.shaw.ca/parz/doc/ml1.html
   3. http://members.shaw.ca/parz/ml1-exe-win32.zip
   4. http://members.shaw.ca/parz/doc/ml1.html
   5. http://members.shaw.ca/parz/doc/UserMan.html
   6. http://members.shaw.ca/parz/ml1src.zip
   7. http://members.shaw.ca/parz/doc/GNU-GPL.html
   8. http://members.shaw.ca/parz/doc/ml1.html
   9. http://members.shaw.ca/parz/doc/TheMLIMacroProcessor.html
  10. http://members.shaw.ca/parz/doc/UserMan.html
  11. mailto:ml1@shaw.ca
  12. http://www.digits.com/
