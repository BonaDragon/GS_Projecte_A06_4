package com.asistencia.asistencia.service;

import java.util.List;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import com.asistencia.asistencia.model.targeta;
import com.asistencia.asistencia.repository.targetaRepository;
    
@Service
public class targetaService {
    
    @Autowired
    targetaRepository targetaRepository;

    public List<targeta> findAllTargeta() {
        return targetaRepository.findAllTargeta();
    }
    
}
