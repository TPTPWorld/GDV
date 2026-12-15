fof(p_implies_q,axiom,
    p => q ).

fof(q_implies_r,axiom,
    q => r ).

fof(assume_p,assumption,
    p,
    introduced(assumption,[],[]) ).

fof(get_to_q,plain,
    q,
    inference(mp,[status(thm),assumptions([assume_p])],[assume_p,p_implies_q]) ).

fof(get_to_r,plain,
    r,
    inference(mp,[status(thm),assumptions([assume_p])],[get_to_q,q_implies_r]) ).

fof(p_implies_r,plain,
    p => r,
    inference(mp,[status(thm),discharge(add_antecedent,[assume_p])],[assume_p,get_to_r]) ).

