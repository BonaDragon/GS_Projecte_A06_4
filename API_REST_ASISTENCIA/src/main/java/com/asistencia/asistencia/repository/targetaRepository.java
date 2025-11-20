package com.asistencia.asistencia.repository;

import java.sql.Date;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.List;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;
import com.asistencia.asistencia.model.targeta;

@Repository
public class targetaRepository {

    @Autowired
    private JdbcTemplate jdbcTemplate;

    private final RowMapper<targeta> targetaRowMapper = new RowMapper<targeta>() {
        @Override
        public targeta mapRow(ResultSet rs, int rowNum) throws SQLException {
            targeta targeta = new targeta();
            targeta.setIdTargeta(rs.getInt("id_targeta"));
            targeta.setIdUsuari(rs.getInt("id_usuari"));
            targeta.setUidTargeta(rs.getString("uid_targeta"));
            targeta.setDataActivacio(rs.getDate("data_activacio").toLocalDate());
            targeta.setActiva(rs.getBoolean("activa"));
            
            Date data_desactivacio = rs.getDate("data_desactivacio");
            if (!rs.wasNull()) {
                targeta.setDataDesactivacio(data_desactivacio.toLocalDate());
            } else {
                targeta.setDataDesactivacio(null);
            }

            int idUsuari = rs.getInt("id_usuari");
            if (!rs.wasNull()) {
                targeta.setIdUsuari(idUsuari);
            } else {
                targeta.setIdUsuari(null);
            }
            
            return targeta;
        }
    };

    public List<targeta> findAllTargeta() {
        String sql = "SELECT * FROM targetes";
        return jdbcTemplate.query(sql, targetaRowMapper);
    }
}
