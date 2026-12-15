% Running_in_auto_input_syntax_mode. Trying TPTP
% Refutation_found. Thanks_to Tanya!
% SZS status Unsatisfiable_for COM003-1
% SZS output_start Proof_for COM003-1
cnf(1,axiom,
    ( program(f2(X0))
    | ~ algorithm(X0)
    | program(c1) ) ).

cnf(2,axiom,
    ( decides(c1,X1,X2)
    | program(f2(X0))
    | ~ program(X1)
    | ~ algorithm(X0) ) ).

cnf(3,axiom,
    ( ~ decides(X0,f2(X0),f1(X0))
    | ~ algorithm(X0)
    | program(c1) ) ).

cnf(4,axiom,
    ( ~ decides(X0,f2(X0),f1(X0))
    | ~ algorithm(X0)
    | ~ program(X1)
    | decides(c1,X1,X2) ) ).

cnf(5,axiom,
    ( ~ program(X0)
    | program(f4(X0))
    | ~ program(X1)
    | ~ halts2(X1,X2)
    | halts3(X0,X1,X2) ) ).

cnf(6,axiom,
    ( ~ halts2(X1,X2)
    | program(f4(X0))
    | ~ program(X1)
    | ~ program(X0)
    | outputs(X0,good) ) ).

cnf(7,axiom,
    ( halts3(X0,X1,X2)
    | program(f4(X0))
    | ~ program(X1)
    | halts2(X1,X2)
    | ~ program(X0) ) ).

cnf(8,axiom,
    ( outputs(X0,bad)
    | halts2(X1,X2)
    | ~ program(X1)
    | program(f4(X0))
    | ~ program(X0) ) ).

cnf(9,axiom,
    ( ~ program(X0)
    | ~ decides(X0,f4(X0),f3(X0))
    | ~ program(X1)
    | ~ halts2(X1,X2)
    | halts3(X0,X1,X2) ) ).

cnf(10,axiom,
    ( ~ decides(X0,f4(X0),f3(X0))
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X2)
    | outputs(X0,good) ) ).

cnf(11,axiom,
    ( ~ decides(X0,f4(X0),f3(X0))
    | ~ program(X0)
    | ~ program(X1)
    | halts2(X1,X2)
    | halts3(X0,X1,X2) ) ).

cnf(12,axiom,
    ( ~ decides(X0,f4(X0),f3(X0))
    | ~ program(X0)
    | ~ program(X1)
    | halts2(X1,X2)
    | outputs(X0,bad) ) ).

cnf(13,axiom,
    ( program(f5(X0))
    | ~ program(X0)
    | program(c2) ) ).

cnf(14,axiom,
    ( ~ program(X0)
    | program(f5(X0))
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | halts2(c2,X1) ) ).

cnf(15,axiom,
    ( ~ halts2(X1,X1)
    | program(f5(X0))
    | ~ program(X1)
    | ~ program(X0)
    | outputs(c2,good) ) ).

cnf(16,axiom,
    ( halts2(c2,X1)
    | halts2(X1,X1)
    | program(f5(X0))
    | ~ program(X1)
    | ~ program(X0) ) ).

cnf(17,axiom,
    ( outputs(c2,bad)
    | halts2(X1,X1)
    | program(f5(X0))
    | ~ program(X1)
    | ~ program(X0) ) ).

cnf(18,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | halts2(f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,bad)
    | program(c2) ) ).

cnf(19,axiom,
    ( ~ program(X0)
    | halts2(f5(X0),f5(X0))
    | ~ halts3(X0,f5(X0),f5(X0))
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | halts2(c2,X1) ) ).

cnf(20,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | halts2(f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | outputs(c2,good) ) ).

cnf(21,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | halts2(f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(X1,X1)
    | halts2(c2,X1) ) ).

cnf(22,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | halts2(f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(X1,X1)
    | outputs(c2,bad) ) ).

cnf(23,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ halts2(f5(X0),f5(X0))
    | program(c2) ) ).

cnf(24,axiom,
    ( ~ program(X0)
    | ~ halts3(X0,f5(X0),f5(X0))
    | ~ outputs(X0,good)
    | ~ halts2(f5(X0),f5(X0))
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | halts2(c2,X1) ) ).

cnf(25,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ halts2(f5(X0),f5(X0))
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | outputs(c2,good) ) ).

cnf(26,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ halts2(f5(X0),f5(X0))
    | ~ program(X1)
    | halts2(X1,X1)
    | halts2(c2,X1) ) ).

cnf(27,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ halts2(f5(X0),f5(X0))
    | ~ program(X1)
    | halts2(X1,X1)
    | outputs(c2,bad) ) ).

cnf(28,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | program(c2) ) ).

cnf(29,axiom,
    ( ~ program(X0)
    | ~ halts3(X0,f5(X0),f5(X0))
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | halts2(c2,X1) ) ).

cnf(30,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | outputs(c2,good) ) ).

cnf(31,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(X1,X1)
    | halts2(c2,X1) ) ).

cnf(32,axiom,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(X1,X1)
    | outputs(c2,bad) ) ).

cnf(33,axiom,
    ( program(f6(X0))
    | ~ program(X0)
    | program(c3) ) ).

cnf(34,axiom,
    ( ~ halts2(c3,X1)
    | program(f6(X0))
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ program(X0) ) ).

cnf(35,axiom,
    ( halts2(c3,X1)
    | halts2(X1,X1)
    | program(f6(X0))
    | ~ program(X1)
    | ~ program(X0) ) ).

cnf(36,axiom,
    ( outputs(c3,bad)
    | halts2(X1,X1)
    | program(f6(X0))
    | ~ program(X1)
    | ~ program(X0) ) ).

cnf(37,axiom,
    ( halts2(f6(X0),f6(X0))
    | ~ program(X0)
    | ~ halts2(X0,f6(X0))
    | ~ outputs(X0,bad)
    | program(c3) ) ).

cnf(38,axiom,
    ( ~ halts2(X0,f6(X0))
    | halts2(f6(X0),f6(X0))
    | ~ program(X0)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1) ) ).

cnf(39,axiom,
    ( ~ halts2(X0,f6(X0))
    | halts2(f6(X0),f6(X0))
    | ~ program(X0)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(X1,X1)
    | halts2(c3,X1) ) ).

cnf(40,axiom,
    ( ~ halts2(X0,f6(X0))
    | halts2(f6(X0),f6(X0))
    | ~ program(X0)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(X1,X1)
    | outputs(c3,bad) ) ).

cnf(41,axiom,
    ( ~ halts2(f6(X0),f6(X0))
    | ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | program(c3) ) ).

cnf(42,axiom,
    ( ~ halts2(f6(X0),f6(X0))
    | ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1) ) ).

cnf(43,axiom,
    ( ~ halts2(f6(X0),f6(X0))
    | ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | halts2(X1,X1)
    | halts2(c3,X1) ) ).

cnf(44,axiom,
    ( ~ halts2(f6(X0),f6(X0))
    | ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | halts2(X1,X1)
    | outputs(c3,bad) ) ).

cnf(45,axiom,
    ( ~ halts2(X0,f6(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | program(c3) ) ).

cnf(46,axiom,
    ( ~ halts2(X0,f6(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1) ) ).

cnf(47,axiom,
    ( ~ halts2(X0,f6(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(X1,X1)
    | halts2(c3,X1) ) ).

cnf(48,axiom,
    ( ~ halts2(X0,f6(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(X1,X1)
    | outputs(c3,bad) ) ).

cnf(49,negated_conjecture,
    algorithm(c4) ).

cnf(50,negated_conjecture,
    ( decides(c4,X0,X1)
    | ~ program(X0) ) ).

cnf(52,plain,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,good)
    | ~ halts2(f5(X0),f5(X0))
    | ~ program(X1)
    | halts2(c2,X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[24,26]) ).

cnf(53,plain,
    ( ~ halts3(X0,f5(X0),f5(X0))
    | halts2(f5(X0),f5(X0))
    | ~ program(X0)
    | ~ outputs(X0,bad)
    | ~ program(X1)
    | halts2(c2,X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[19,21]) ).

cnf(54,plain,
    ( halts2(c2,X1)
    | program(f5(X0))
    | ~ program(X1)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[14,16]) ).

cnf(55,plain,
    ( ~ decides(X0,f4(X0),f3(X0))
    | ~ program(X0)
    | ~ program(X1)
    | halts3(X0,X1,X2) ),
    inference(forward_subsumption_resolution,[status(thm)],[9,11]) ).

cnf(56,plain,
    ( halts3(X0,X1,X2)
    | program(f4(X0))
    | ~ program(X1)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[5,7]) ).

cnf(57,plain,
    ( ~ algorithm(c4)
    | program(c1)
    | ~ program(f2(c4)) ),
    inference(resolution,[status(thm)],[3,50]) ).

cnf(58,plain,
    ( ~ program(f2(c4))
    | program(c1) ),
    inference(forward_subsumption_resolution,[status(thm)],[57,49]) ).

cnf(61,plain,
    ( program(c1)
    | ~ algorithm(c4)
    | program(c1) ),
    inference(resolution,[status(thm)],[58,1]) ).

cnf(62,plain,
    ( program(c1)
    | ~ algorithm(c4) ),
    inference(duplicate_literal_removal,[status(thm)],[61]) ).

cnf(63,plain,
    program(c1),
    inference(forward_subsumption_resolution,[status(thm)],[62,49]) ).

cnf(78,plain,
    ( program(f5(X0))
    | ~ program(c2)
    | ~ program(X0)
    | outputs(c2,good)
    | program(f5(X1))
    | ~ program(c2)
    | ~ program(X1) ),
    inference(resolution,[status(thm)],[15,54]) ).

cnf(81,plain,
    ( program(f5(X0))
    | ~ program(c2)
    | ~ program(X0)
    | outputs(c2,good)
    | program(f5(X1))
    | ~ program(X1) ),
    inference(duplicate_literal_removal,[status(thm)],[78]) ).

cnf(82,plain,
    ( outputs(c2,good)
    | program(f5(X1))
    | program(f5(X0))
    | ~ program(X0)
    | ~ program(X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[81,13]) ).

cnf(102,plain,
    ( halts2(c3,c3)
    | program(f6(X0))
    | ~ program(c3)
    | ~ program(X0) ),
    inference(factoring,[status(thm)],[35]) ).

cnf(106,plain,
    ( halts2(c3,c3)
    | program(f6(X0))
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[102,33]) ).

cnf(112,plain,
    ( program(f6(X0))
    | ~ program(X0)
    | program(f6(X1))
    | ~ program(c3)
    | ~ halts2(c3,c3)
    | ~ program(X1) ),
    inference(resolution,[status(thm)],[106,34]) ).

cnf(116,plain,
    ( program(f6(X0))
    | ~ program(X0)
    | program(f6(X1))
    | ~ halts2(c3,c3)
    | ~ program(X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[112,33]) ).

cnf(117,plain,
    ( program(f6(X1))
    | program(f6(X0))
    | ~ program(X0)
    | ~ program(X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[116,106]) ).

cnf(126,plain,
    ( program(f6(X0))
    | ~ program(X0)
    | ~ program(X0) ),
    inference(factoring,[status(thm)],[117]) ).

cnf(127,plain,
    ( program(f6(X0))
    | ~ program(X0) ),
    inference(duplicate_literal_removal,[status(thm)],[126]) ).

cnf(128,plain,
    ( ~ algorithm(c4)
    | ~ program(X0)
    | decides(c1,X0,X1)
    | ~ program(f2(c4)) ),
    inference(resolution,[status(thm)],[4,50]) ).

cnf(131,plain,
    ( ~ algorithm(c4)
    | ~ program(X0)
    | decides(c1,X0,X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[128,2]) ).

cnf(132,plain,
    ( decides(c1,X0,X1)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[131,49]) ).

cnf(161,plain,
    ( outputs(c2,good)
    | program(f5(X0))
    | ~ program(X0)
    | ~ program(X0) ),
    inference(factoring,[status(thm)],[82]) ).

cnf(162,plain,
    ( outputs(c2,good)
    | program(f5(X0))
    | ~ program(X0) ),
    inference(duplicate_literal_removal,[status(thm)],[161]) ).

cnf(172,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | halts3(c1,X0,X1)
    | ~ program(f4(c1)) ),
    inference(resolution,[status(thm)],[55,132]) ).

cnf(175,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | halts3(c1,X0,X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[172,56]) ).

cnf(178,plain,
    ( halts3(c1,X0,X1)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[175,63]) ).

cnf(184,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | ~ halts2(X0,X1)
    | outputs(c1,good)
    | ~ program(f4(c1)) ),
    inference(resolution,[status(thm)],[10,132]) ).

cnf(187,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | ~ halts2(X0,X1)
    | outputs(c1,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[184,6]) ).

cnf(190,plain,
    ( ~ halts2(X0,X1)
    | ~ program(X0)
    | outputs(c1,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[187,63]) ).

cnf(198,plain,
    ~ program(c4),
    inference(resolution_subsumption,[status(thm)],[50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(221,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | halts2(X0,X1)
    | outputs(c1,bad)
    | ~ program(f4(c1)) ),
    inference(resolution,[status(thm)],[12,132]) ).

cnf(224,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | halts2(X0,X1)
    | outputs(c1,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[221,8]) ).

cnf(227,plain,
    ( outputs(c1,bad)
    | halts2(X0,X1)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[224,63]) ).

cnf(233,plain,
    ( outputs(c1,bad)
    | ~ program(X0)
    | ~ program(X0)
    | outputs(c1,good) ),
    inference(resolution,[status(thm)],[227,190]) ).

cnf(241,plain,
    ( ~ program(X0)
    | outputs(c1,bad)
    | outputs(c1,good) ),
    inference(duplicate_literal_removal,[status(thm)],[233]) ).

cnf(258,plain,
    ( outputs(c1,good)
    | outputs(c1,bad) ),
    inference(resolution,[status(thm)],[241,63]) ).

cnf(278,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | program(c3)
    | outputs(c1,bad)
    | ~ program(f6(X0)) ),
    inference(resolution,[status(thm)],[41,227]) ).

cnf(289,plain,
    ( ~ outputs(X0,good)
    | ~ program(X0)
    | program(c3)
    | outputs(c1,bad)
    | ~ program(f6(X0)) ),
    inference(forward_subsumption_resolution,[status(thm)],[278,227]) ).

cnf(291,plain,
    ( ~ outputs(X0,good)
    | ~ program(X0)
    | program(c3)
    | outputs(c1,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[289,33]) ).

cnf(326,plain,
    ( halts2(f5(c1),f5(c1))
    | ~ program(c1)
    | ~ outputs(c1,bad)
    | program(c2)
    | ~ program(f5(c1)) ),
    inference(resolution,[status(thm)],[18,178]) ).

cnf(329,plain,
    ( halts2(f5(c1),f5(c1))
    | ~ program(c1)
    | program(c2)
    | ~ program(f5(c1)) ),
    inference(forward_subsumption_resolution,[status(thm)],[326,227]) ).

cnf(332,plain,
    ( halts2(f5(c1),f5(c1))
    | ~ program(c1)
    | program(c2) ),
    inference(forward_subsumption_resolution,[status(thm)],[329,13]) ).

cnf(333,plain,
    ( halts2(f5(c1),f5(c1))
    | program(c2) ),
    inference(forward_subsumption_resolution,[status(thm)],[332,63]) ).

cnf(342,plain,
    ( ~ program(c1)
    | ~ outputs(c1,good)
    | ~ halts2(f5(c1),f5(c1))
    | program(c2)
    | ~ program(f5(c1)) ),
    inference(resolution,[status(thm)],[23,178]) ).

cnf(345,plain,
    ( ~ program(c1)
    | ~ halts2(f5(c1),f5(c1))
    | program(c2)
    | ~ program(f5(c1)) ),
    inference(forward_subsumption_resolution,[status(thm)],[342,190]) ).

cnf(347,plain,
    ( ~ program(c1)
    | ~ halts2(f5(c1),f5(c1))
    | program(c2) ),
    inference(forward_subsumption_resolution,[status(thm)],[345,13]) ).

cnf(348,plain,
    ( ~ program(c1)
    | program(c2) ),
    inference(forward_subsumption_resolution,[status(thm)],[347,333]) ).

cnf(349,plain,
    program(c2),
    inference(forward_subsumption_resolution,[status(thm)],[348,63]) ).

cnf(496,plain,
    ( program(c2)
    | outputs(X1,X0) ),
    inference(resolution_subsumption,[status(thm)],[349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(499,plain,
    ( ~ program(c2)
    | ~ outputs(c2,good)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0)
    | program(f5(X1))
    | ~ program(f6(c2))
    | ~ program(X1) ),
    inference(resolution,[status(thm)],[46,54]) ).

cnf(502,plain,
    ( ~ program(c2)
    | ~ outputs(c2,good)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0)
    | program(f5(X1))
    | ~ program(X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[499,34]) ).

cnf(505,plain,
    ( ~ program(c2)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0)
    | program(f5(X1))
    | ~ program(X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[502,15]) ).

cnf(506,plain,
    ( ~ outputs(c2,bad)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0)
    | program(f5(X1))
    | ~ program(X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[505,13]) ).

cnf(623,plain,
    ( ~ program(c1)
    | ~ outputs(c1,good)
    | ~ halts2(f5(c1),f5(c1))
    | ~ program(X0)
    | halts2(c2,X0)
    | ~ program(f5(c1)) ),
    inference(resolution,[status(thm)],[52,178]) ).

cnf(626,plain,
    ( ~ program(c1)
    | ~ halts2(f5(c1),f5(c1))
    | ~ program(X0)
    | halts2(c2,X0)
    | ~ program(f5(c1)) ),
    inference(forward_subsumption_resolution,[status(thm)],[623,190]) ).

cnf(628,plain,
    ( ~ program(c1)
    | ~ halts2(f5(c1),f5(c1))
    | ~ program(X0)
    | halts2(c2,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[626,54]) ).

cnf(630,plain,
    ( ~ halts2(f5(c1),f5(c1))
    | ~ program(X0)
    | halts2(c2,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[628,63]) ).

cnf(671,plain,
    ( halts2(f5(c1),f5(c1))
    | ~ program(c1)
    | ~ outputs(c1,bad)
    | ~ program(X0)
    | halts2(c2,X0)
    | ~ program(f5(c1)) ),
    inference(resolution,[status(thm)],[53,178]) ).

cnf(674,plain,
    ( halts2(f5(c1),f5(c1))
    | ~ program(c1)
    | ~ program(X0)
    | halts2(c2,X0)
    | ~ program(f5(c1)) ),
    inference(forward_subsumption_resolution,[status(thm)],[671,227]) ).

cnf(677,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | halts2(c2,X0)
    | ~ program(f5(c1)) ),
    inference(forward_subsumption_resolution,[status(thm)],[674,630]) ).

cnf(680,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | halts2(c2,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[677,54]) ).

cnf(683,plain,
    ( halts2(c2,X0)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[680,63]) ).

cnf(689,plain,
    ( ~ program(X0)
    | ~ program(c2)
    | outputs(c1,good) ),
    inference(resolution,[status(thm)],[683,190]) ).

cnf(690,plain,
    ( ~ program(X0)
    | program(f4(X1))
    | ~ program(c2)
    | ~ program(X1)
    | outputs(X1,good) ),
    inference(resolution,[status(thm)],[683,6]) ).

cnf(693,plain,
    ( ~ program(f6(c2))
    | ~ program(c2)
    | ~ outputs(c2,good)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | halts2(X0,X0)
    | halts2(c3,X0) ),
    inference(resolution,[status(thm)],[683,47]) ).

cnf(694,plain,
    ( ~ program(f6(c2))
    | ~ program(c2)
    | ~ outputs(c2,good)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0) ),
    inference(resolution,[status(thm)],[683,46]) ).

cnf(695,plain,
    ( ~ program(f6(c2))
    | ~ program(c2)
    | ~ outputs(c2,good)
    | ~ outputs(c2,bad)
    | program(c3) ),
    inference(resolution,[status(thm)],[683,45]) ).

cnf(697,plain,
    ( ~ program(c2)
    | ~ outputs(c2,good)
    | ~ outputs(c2,bad)
    | program(c3) ),
    inference(forward_subsumption_resolution,[status(thm)],[695,127]) ).

cnf(698,plain,
    ( ~ program(c2)
    | ~ outputs(c2,good)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[694,34]) ).

cnf(699,plain,
    ( ~ program(c2)
    | ~ outputs(c2,good)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | halts2(X0,X0)
    | halts2(c3,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[693,35]) ).

cnf(701,plain,
    ( ~ program(X1)
    | program(f4(X1))
    | ~ program(X0)
    | outputs(X1,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[690,349]) ).

cnf(702,plain,
    ( ~ program(X0)
    | outputs(c1,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[689,349]) ).

cnf(703,plain,
    ( ~ outputs(c2,bad)
    | ~ outputs(c2,good)
    | program(c3) ),
    inference(forward_subsumption_resolution,[status(thm)],[697,349]) ).

cnf(704,plain,
    ( ~ outputs(c2,bad)
    | ~ outputs(c2,good)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[698,349]) ).

cnf(705,plain,
    ( ~ outputs(c2,bad)
    | ~ outputs(c2,good)
    | ~ program(X0)
    | halts2(X0,X0)
    | halts2(c3,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[699,349]) ).

cnf(734,plain,
    outputs(c1,good),
    inference(resolution,[status(thm)],[702,349]) ).

cnf(758,plain,
    ( ~ program(c1)
    | ~ outputs(c1,good)
    | ~ outputs(c1,bad)
    | ~ program(X0)
    | halts2(X0,X0)
    | outputs(c2,bad)
    | ~ program(f5(c1)) ),
    inference(resolution,[status(thm)],[32,178]) ).

cnf(761,plain,
    ( ~ program(c1)
    | ~ outputs(c1,good)
    | ~ outputs(c1,bad)
    | ~ program(X0)
    | halts2(X0,X0)
    | outputs(c2,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[758,17]) ).

cnf(764,plain,
    ( ~ program(c1)
    | ~ outputs(c1,good)
    | ~ program(X0)
    | halts2(X0,X0)
    | outputs(c2,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[761,227]) ).

cnf(767,plain,
    ( ~ outputs(c1,good)
    | ~ program(X0)
    | halts2(X0,X0)
    | outputs(c2,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[764,63]) ).

cnf(770,plain,
    ( outputs(c2,bad)
    | halts2(X0,X0)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[767,734]) ).

cnf(964,plain,
    ( program(X0)
    | outputs(c1,good) ),
    inference(resolution_subsumption,[status(thm)],[734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(967,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0)
    | ~ program(f6(c2)) ),
    inference(resolution,[status(thm)],[38,683]) ).

cnf(972,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0)
    | ~ program(f6(c2)) ),
    inference(forward_subsumption_resolution,[status(thm)],[967,770]) ).

cnf(976,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[972,34]) ).

cnf(978,plain,
    ( ~ halts2(c3,X0)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | halts2(f6(c2),f6(c2)) ),
    inference(forward_subsumption_resolution,[status(thm)],[976,349]) ).

cnf(999,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | halts2(X0,X0)
    | halts2(c3,X0)
    | ~ program(f6(c2)) ),
    inference(resolution,[status(thm)],[39,683]) ).

cnf(1004,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | halts2(X0,X0)
    | halts2(c3,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[999,35]) ).

cnf(1007,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ program(X0)
    | halts2(X0,X0)
    | halts2(c3,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[1004,770]) ).

cnf(1008,plain,
    ( halts2(f6(c2),f6(c2))
    | halts2(c3,X0)
    | halts2(X0,X0)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[1007,349]) ).

cnf(1012,plain,
    ( ~ outputs(c2,good)
    | program(c3)
    | halts2(X0,X0)
    | ~ program(X0) ),
    inference(resolution,[status(thm)],[703,770]) ).

cnf(1020,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | halts2(X0,X0)
    | outputs(c3,bad)
    | ~ program(f6(c2)) ),
    inference(resolution,[status(thm)],[40,683]) ).

cnf(1025,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ outputs(c2,bad)
    | ~ program(X0)
    | halts2(X0,X0)
    | outputs(c3,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[1020,36]) ).

cnf(1027,plain,
    ( halts2(f6(c2),f6(c2))
    | ~ program(c2)
    | ~ program(X0)
    | halts2(X0,X0)
    | outputs(c3,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[1025,770]) ).

cnf(1028,plain,
    ( halts2(f6(c2),f6(c2))
    | halts2(X0,X0)
    | ~ program(X0)
    | outputs(c3,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[1027,349]) ).

cnf(1041,plain,
    ( ~ program(c1)
    | program(c3)
    | outputs(c1,bad)
    | outputs(c1,bad) ),
    inference(resolution,[status(thm)],[291,258]) ).

cnf(1042,plain,
    ( ~ program(c1)
    | program(c3)
    | outputs(c1,bad) ),
    inference(duplicate_literal_removal,[status(thm)],[1041]) ).

cnf(1043,plain,
    ( outputs(c1,bad)
    | program(c3) ),
    inference(forward_subsumption_resolution,[status(thm)],[1042,63]) ).

cnf(1048,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(c1,bad)
    | ~ program(f6(X0)) ),
    inference(resolution,[status(thm)],[42,227]) ).

cnf(1049,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(X2,bad)
    | ~ program(f6(X0))
    | program(f4(X2))
    | ~ program(X2) ),
    inference(resolution,[status(thm)],[42,8]) ).

cnf(1050,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(c2,bad)
    | ~ program(f6(X0)) ),
    inference(resolution,[status(thm)],[42,770]) ).

cnf(1053,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(c2,bad)
    | program(f5(X2))
    | ~ program(f6(X0))
    | ~ program(X2) ),
    inference(resolution,[status(thm)],[42,17]) ).

cnf(1057,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(c2,bad)
    | program(f5(X2))
    | ~ program(X2) ),
    inference(forward_subsumption_resolution,[status(thm)],[1053,34]) ).

cnf(1058,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(c2,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[1050,34]) ).

cnf(1059,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(X2,bad)
    | program(f4(X2))
    | ~ program(X2) ),
    inference(forward_subsumption_resolution,[status(thm)],[1049,34]) ).

cnf(1060,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(c1,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[1048,34]) ).

cnf(1061,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | program(f5(X2))
    | ~ program(X2) ),
    inference(forward_subsumption_resolution,[status(thm)],[1057,506]) ).

cnf(1062,plain,
    ( ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(c3,X1)
    | outputs(c2,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[1058,770]) ).

cnf(1063,plain,
    ( ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(X2,bad)
    | program(f4(X2))
    | ~ program(X2) ),
    inference(forward_subsumption_resolution,[status(thm)],[1059,8]) ).

cnf(1064,plain,
    ( ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(X1,X1)
    | ~ halts2(c3,X1)
    | outputs(c1,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[1060,227]) ).

cnf(1065,plain,
    ( ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(c3,X1)
    | outputs(X2,bad)
    | program(f4(X2))
    | ~ program(X2) ),
    inference(forward_subsumption_resolution,[status(thm)],[1063,8]) ).

cnf(1066,plain,
    ( ~ outputs(X0,good)
    | ~ program(X0)
    | ~ program(X1)
    | ~ halts2(c3,X1)
    | outputs(c1,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[1064,227]) ).

cnf(1118,plain,
    ( halts2(f5(c1),f5(c1))
    | ~ program(c1)
    | ~ outputs(c1,bad)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | outputs(c2,good)
    | ~ program(f5(c1)) ),
    inference(resolution,[status(thm)],[20,178]) ).

cnf(1121,plain,
    ( halts2(f5(c1),f5(c1))
    | ~ program(c1)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | outputs(c2,good)
    | ~ program(f5(c1)) ),
    inference(forward_subsumption_resolution,[status(thm)],[1118,227]) ).

cnf(1124,plain,
    ( halts2(f5(c1),f5(c1))
    | ~ program(c1)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | outputs(c2,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[1121,162]) ).

cnf(1125,plain,
    ( ~ halts2(X0,X0)
    | ~ program(X0)
    | halts2(f5(c1),f5(c1))
    | outputs(c2,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[1124,63]) ).

cnf(1217,plain,
    ( ~ program(c1)
    | ~ outputs(c1,good)
    | ~ halts2(f5(c1),f5(c1))
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | outputs(c2,good)
    | ~ program(f5(c1)) ),
    inference(resolution,[status(thm)],[25,178]) ).

cnf(1220,plain,
    ( ~ program(c1)
    | ~ outputs(c1,good)
    | ~ halts2(f5(c1),f5(c1))
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | outputs(c2,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[1217,15]) ).

cnf(1222,plain,
    ( ~ program(c1)
    | ~ halts2(f5(c1),f5(c1))
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | outputs(c2,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[1220,190]) ).

cnf(1224,plain,
    ( ~ program(c1)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | outputs(c2,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[1222,1125]) ).

cnf(1225,plain,
    ( ~ halts2(X0,X0)
    | ~ program(X0)
    | outputs(c2,good) ),
    inference(forward_subsumption_resolution,[status(thm)],[1224,63]) ).

cnf(1241,plain,
    ( ~ program(c2)
    | outputs(c2,good)
    | ~ program(c2) ),
    inference(resolution,[status(thm)],[1225,683]) ).

cnf(1246,plain,
    ( ~ program(c2)
    | outputs(c2,good) ),
    inference(duplicate_literal_removal,[status(thm)],[1241]) ).

cnf(1255,plain,
    outputs(c2,good),
    inference(forward_subsumption_resolution,[status(thm)],[1246,349]) ).

cnf(1454,plain,
    ( outputs(X2,X1)
    | outputs(c2,good) ),
    inference(resolution_subsumption,[status(thm)],[1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(1530,plain,
    ( halts2(X0,X0)
    | program(c3)
    | ~ program(X0) ),
    inference(resolution,[status(thm)],[1012,1255]) ).

cnf(1573,plain,
    ( program(c3)
    | ~ program(f6(X0))
    | ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0)
    | program(c3) ),
    inference(resolution,[status(thm)],[1530,41]) ).

cnf(1578,plain,
    ( program(c3)
    | ~ program(f6(X0))
    | ~ halts2(X0,f6(X0))
    | ~ outputs(X0,good)
    | ~ program(X0) ),
    inference(duplicate_literal_removal,[status(thm)],[1573]) ).

cnf(1584,plain,
    ( ~ halts2(X0,f6(X0))
    | program(c3)
    | ~ outputs(X0,good)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[1578,33]) ).

cnf(1667,plain,
    halts3(X3,X0,X1),
    inference(resolution_subsumption,[status(thm)],[1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(1973,plain,
    ( ~ program(X0)
    | halts2(X0,X1)
    | outputs(c1,bad)
    | ~ algorithm(X2) ),
    inference(resolution_subsumption,[status(thm)],[227,1667,1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(2129,plain,
    ( program(c3)
    | ~ outputs(c2,good)
    | ~ program(c2)
    | ~ program(f6(c2)) ),
    inference(resolution,[status(thm)],[1584,683]) ).

cnf(2135,plain,
    ( program(c3)
    | ~ outputs(c2,good)
    | ~ program(c2) ),
    inference(forward_subsumption_resolution,[status(thm)],[2129,33]) ).

cnf(2138,plain,
    ( program(c3)
    | ~ program(c2) ),
    inference(forward_subsumption_resolution,[status(thm)],[2135,1255]) ).

cnf(2140,plain,
    program(c3),
    inference(forward_subsumption_resolution,[status(thm)],[2138,349]) ).

cnf(2554,plain,
    ( program(f4(X0))
    | ~ program(X0)
    | outputs(X0,good)
    | ~ program(X2)
    | ~ program(X1) ),
    inference(resolution_subsumption,[status(thm)],[63,132,701,1973,227,1667,1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(3206,plain,
    ( program(c3)
    | ~ program(X0) ),
    inference(resolution_subsumption,[status(thm)],[2140,2554,63,132,701,1973,227,1667,1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(3564,plain,
    ( ~ program(c2)
    | ~ program(X0)
    | ~ halts2(c3,X0)
    | outputs(c1,bad) ),
    inference(resolution,[status(thm)],[1066,1255]) ).

cnf(3574,plain,
    ( ~ halts2(c3,X0)
    | ~ program(X0)
    | outputs(c1,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[3564,349]) ).

cnf(3668,plain,
    ( ~ program(X0)
    | outputs(c1,bad)
    | outputs(c1,bad)
    | ~ program(c3) ),
    inference(resolution,[status(thm)],[3574,227]) ).

cnf(3676,plain,
    ( ~ program(X0)
    | outputs(c1,bad)
    | ~ program(c3) ),
    inference(duplicate_literal_removal,[status(thm)],[3668]) ).

cnf(3681,plain,
    ( ~ program(X0)
    | outputs(c1,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[3676,1043]) ).

cnf(3771,plain,
    outputs(c1,bad),
    inference(resolution,[status(thm)],[3681,2140]) ).

cnf(4227,plain,
    ( program(X1)
    | outputs(c1,bad) ),
    inference(resolution_subsumption,[status(thm)],[3681,3574,3771,3206,2140,2554,63,132,701,1973,227,1667,1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(4929,plain,
    ( ~ program(X0)
    | ~ outputs(X0,good)
    | ~ outputs(X0,X3)
    | ~ program(X1)
    | ~ halts2(c3,X1)
    | outputs(X2,bad)
    | program(f4(X2))
    | ~ program(X2) ),
    inference(resolution_subsumption,[status(thm)],[1065,4227,3681,3574,3771,3206,2140,2554,63,132,701,1973,227,1667,1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(5526,plain,
    ( ~ halts2(X0,f6(X0))
    | halts2(c2,f6(X0))
    | ~ halts2(X1,X1)
    | ~ program(X1) ),
    inference(resolution_subsumption,[status(thm)],[4929,1065,4227,3681,3574,3771,3206,2140,2554,63,132,701,1973,227,1667,1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(5996,plain,
    ( outputs(X2,bad)
    | halts2(f6(c2),f6(c2)) ),
    inference(resolution_subsumption,[status(thm)],[1028,1061,1008,978,5526,4929,1065,4227,3681,3574,3771,3206,2140,2554,63,132,701,1973,227,1667,1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(6917,plain,
    ( ~ halts2(c3,X0)
    | ~ halts2(X0,X0)
    | ~ program(X2)
    | halts2(X2,X2) ),
    inference(resolution_subsumption,[status(thm)],[5996,1028,1061,1008,978,5526,4929,1065,4227,3681,3574,3771,3206,2140,2554,63,132,701,1973,227,1667,1454,1255,1225,770,964,734,683,127,702,190,496,349,198,50,49,48,47,46,45,44,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1]) ).

cnf(11220,plain,
    ( ~ outputs(c2,good)
    | ~ program(X0)
    | halts2(X0,X0)
    | halts2(c3,X0)
    | halts2(X1,X1)
    | ~ program(X1) ),
    inference(resolution,[status(thm)],[705,770]) ).

cnf(11226,plain,
    ( halts2(c3,X0)
    | halts2(X1,X1)
    | halts2(X0,X0)
    | ~ program(X0)
    | ~ program(X1) ),
    inference(forward_subsumption_resolution,[status(thm)],[11220,1255]) ).

cnf(11429,plain,
    ( halts2(c3,c3)
    | halts2(c3,c3)
    | ~ program(c3)
    | ~ program(c3) ),
    inference(factoring,[status(thm)],[11226]) ).

cnf(11430,plain,
    ( halts2(c3,c3)
    | halts2(X0,X0)
    | ~ program(c3)
    | ~ program(X0) ),
    inference(factoring,[status(thm)],[11226]) ).

cnf(11433,plain,
    ( halts2(c3,c3)
    | ~ program(c3) ),
    inference(duplicate_literal_removal,[status(thm)],[11429]) ).

cnf(11466,plain,
    ( halts2(c3,c3)
    | halts2(X0,X0)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[11430,1530]) ).

cnf(11467,plain,
    halts2(c3,c3),
    inference(forward_subsumption_resolution,[status(thm)],[11433,2140]) ).

cnf(11505,plain,
    ( ~ halts2(c3,c3)
    | ~ program(X0)
    | halts2(X0,X0) ),
    inference(resolution,[status(thm)],[11467,6917]) ).

cnf(11513,plain,
    ( halts2(X0,X0)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[11505,11466]) ).

cnf(11887,plain,
    ( ~ outputs(c2,good)
    | ~ program(c2)
    | ~ program(X0)
    | ~ halts2(c3,X0)
    | outputs(c2,bad)
    | ~ program(f6(c2)) ),
    inference(resolution,[status(thm)],[1062,683]) ).

cnf(11895,plain,
    ( ~ outputs(c2,good)
    | ~ program(c2)
    | ~ program(X0)
    | ~ halts2(c3,X0)
    | outputs(c2,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[11887,127]) ).

cnf(11897,plain,
    ( ~ program(c2)
    | ~ program(X0)
    | ~ halts2(c3,X0)
    | outputs(c2,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[11895,1255]) ).

cnf(11899,plain,
    ( ~ halts2(c3,X0)
    | ~ program(X0)
    | outputs(c2,bad) ),
    inference(forward_subsumption_resolution,[status(thm)],[11897,349]) ).

cnf(11945,plain,
    ( ~ program(c3)
    | outputs(c2,bad)
    | ~ program(c3) ),
    inference(resolution,[status(thm)],[11899,11513]) ).

cnf(11946,plain,
    ( ~ program(c3)
    | outputs(c2,bad) ),
    inference(duplicate_literal_removal,[status(thm)],[11945]) ).

cnf(11958,plain,
    outputs(c2,bad),
    inference(forward_subsumption_resolution,[status(thm)],[11946,2140]) ).

cnf(12006,plain,
    ( ~ outputs(c2,good)
    | ~ program(X0)
    | ~ halts2(X0,X0)
    | ~ halts2(c3,X0) ),
    inference(resolution,[status(thm)],[11958,704]) ).

cnf(12020,plain,
    ( ~ outputs(c2,good)
    | ~ program(X0)
    | ~ halts2(c3,X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[12006,11513]) ).

cnf(12021,plain,
    ( ~ halts2(c3,X0)
    | ~ program(X0) ),
    inference(forward_subsumption_resolution,[status(thm)],[12020,1255]) ).

cnf(12084,plain,
    ( ~ program(c3)
    | ~ program(c3) ),
    inference(resolution,[status(thm)],[12021,11513]) ).

cnf(12085,plain,
    ~ program(c3),
    inference(duplicate_literal_removal,[status(thm)],[12084]) ).

cnf(12097,plain,
    $false,
    inference(forward_subsumption_resolution,[status(thm)],[12085,2140]) ).

% SZS output_end Proof_for COM003-1

