(TeX-add-style-hook "design"
 (function
  (lambda ()
    (LaTeX-add-labels
     "eigenschaften")
    (TeX-run-style-hooks
     "art12"
     "article"
     "12pt"
     "german"
     "umlaut"
     "a4wide"))))

