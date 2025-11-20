package com.asistencia.asistencia.service;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import com.asistencia.asistencia.model.usuari;
import com.asistencia.asistencia.repository.userRepository;

import java.util.List;

@Service
public class userService {

    @Autowired
    userRepository userRepository;

    public List<usuari> findAllUsers() {
        return userRepository.findAll();
    }
}