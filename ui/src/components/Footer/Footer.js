import styles from "./Footer.module.css";

function Footer() {
  return (
    <div className={styles.footer}>
      <div className={styles.leftContent}>Workspace ready / Local session</div>
      <div>Three.js viewport</div>
    </div>
  );
}

export default Footer;
