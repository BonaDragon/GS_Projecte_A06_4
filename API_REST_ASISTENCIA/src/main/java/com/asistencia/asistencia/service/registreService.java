package com.asistencia.asistencia.service;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import com.asistencia.asistencia.model.registre;
import com.asistencia.asistencia.repository.registreRepository;

import java.util.List;

@Service
public class registreService {

    @Autowired
    registreRepository registreRepository;

    public List<registre> findAllRegistres() {
        return registreRepository.findAll();
    }
}